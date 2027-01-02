#pragma once
// On-device menu for the Yoto Mini (ESPHome external component "yoto_menu").
// Open/close: both knob buttons together. Turn a knob: move. Left click: select.
// Right click: back (closes at the top level). Closes itself after 30 s idle.
//
// All device actions are hooks (std::function) bound from YAML in on_boot, so this
// header has no dependency on entity ids.

#include <algorithm>
#include <cstdio>
#include <functional>
#include <string>
#include <utility>
#include <vector>

#include "esphome/components/display/display.h"
#include "esphome/components/yoto_menu/yoto_ui.h"
#include "esphome/components/yoto_storage/yoto_storage.h"
#include "esphome/core/hal.h"
#include "esphome/core/log.h"

#include <esp_heap_caps.h>  // heap_caps_get_largest_free_block() for the cover-art guard
#include <esp_ota_ops.h>  // esp_ota_mark_app_valid_cancel_rollback() for the power-off script

namespace yoto_menu {

using esphome::Color;
using esphome::millis;
using esphome::display::BaseFont;
using esphome::display::Display;
using esphome::display::TextAlign;
using esphome::yoto_storage::DirEntry;
using esphome::yoto_storage::Station;

static constexpr uint32_t IDLE_CLOSE_MS = 30000;
static constexpr int ROWS = 6;
static constexpr int ROW_H = 30;
static constexpr int LIST_Y = 60;

namespace icon = yoto_ui::icon;

struct Item {
  std::string label;
  std::string value;             // shown right-aligned, e.g. "On", "15 min", ">"
  std::function<void()> action;  // run on select (empty = not selectable)
  const char *icon{nullptr};     // shown by the tiles, carousel and list styles
};

enum class Page : uint8_t {
  ROOT,
  STORAGE,
  LINK,
  RADIO,
  RADIO_GENRE,
  BEDTIME,
  NOISE,
  SLEEP,
  SETTINGS,
  SOUND,
  SCREEN,
  CONNECTIONS,
  CARDS,
  POWER,
  INFO,
  CONFIRM
};

static constexpr uint32_t SLEEP_FADE_MS = 45000;  // fade out over the sleep timer's last 45 s

class Menu {
 public:
  // ---- Hooks, bound from YAML ------------------------------------------------
  std::function<bool()> bt_enabled;
  std::function<void(bool)> set_bt;
  std::function<void()> bt_pair;
  std::function<bool()> away_mode;
  std::function<void(bool)> set_away;
  std::function<bool(const std::string &, std::vector<DirEntry> &)> list_dir;
  std::function<void(const std::string &)> play_storage;
  std::function<bool(const std::string &)> has_resume;  // folder has a saved position
  // Internet radio: stations from /stations.txt, and play one (name, url)
  std::function<bool(std::vector<Station> &)> list_stations;
  std::function<void(const std::string &, const std::string &)> play_radio;
  std::function<void()> stop_playback;
  std::function<void(const std::string &)> play_uri;  // e.g. noise://brown
  std::function<void()> sleep_fade;     // the sleep timer is about to end: start fading out
  std::function<void()> sleep_changed;  // the sleep timer was set or cancelled
  std::function<float()> max_volume;    // 0..1
  std::function<void(float)> set_max_volume;
  std::function<bool()> wake_clock;
  std::function<void(bool)> set_wake_clock;
  std::function<void()> start_toothbrush;
  std::function<float()> screen_timeout;
  std::function<void(float)> set_screen_timeout;
  std::function<float()> auto_off;
  std::function<void(float)> set_auto_off;
  std::function<float()> brightness;  // 0..1
  std::function<void(float)> set_brightness;
  std::function<std::vector<std::pair<std::string, std::string>>()> info;
  std::function<int()> theme;              // 0 Bubble, 1 Night Sky, 2 Color Blocks, 3 Classic
  std::function<void(int)> set_theme;
  std::function<int()> menu_style;         // 0 Auto, 1 Tiles, 2 Carousel, 3 List, 4 Compact
  std::function<void(int)> set_menu_style;
  std::function<int()> clock_style;        // 0 Digital, 1 Analog, 2 Minimal
  std::function<void(int)> set_clock_style;
  std::function<bool()> hp_boost;           // headphone volume boost
  std::function<void(bool)> set_hp_boost;
  std::function<bool()> night_auto;
  std::function<void(bool)> set_night_auto;
  std::function<int()> card_removed;       // 0 Keep playing, 1 Pause, 2 Stop
  std::function<void(int)> set_card_removed;
  std::function<bool()> wifi_on;
  std::function<void(bool)> set_wifi;
  std::function<int()> card_mode;          // 0 Always local, 1 Only without Wi-Fi
  std::function<void(int)> set_card_mode;

  std::function<void()> restart;
  std::function<void()> power_off;
  std::function<bool()> settings_locked;  // Settings opens only with a hold of the right knob
  std::function<void(bool)> set_settings_lock;

  // ---- Navigation ---------------------------------------------------------------
  bool is_open() const { return this->open_; }

  void open() {
    this->open_ = true;
    this->toast_until_ = 0;
    this->page_ = Page::ROOT;
    this->sel_ = 0;
    this->top_ = 0;
    this->stack_.clear();
    this->touch_();
  }
  void close() {
    this->open_ = false;
    this->link_target_.clear();
  }

  // "Link a card": true while the menu waits for a card to be scanned
  bool link_pending() const { return this->open_ && this->page_ == Page::LINK && !this->link_target_.empty(); }
  const std::string &link_target() const { return this->link_target_; }
  void toggle() { this->open_ ? this->close() : this->open(); }

  void move(int delta) {
    if (!this->open_)
      return;
    const int n = static_cast<int>(this->build_().size());
    if (n == 0)
      return;
    this->sel_ = std::max(0, std::min(n - 1, this->sel_ + delta));
    this->toast_until_ = 0;
    this->clamp_scroll_(n);
    this->touch_();
  }

  void select() {
    if (!this->open_)
      return;
    this->touch_();
    auto items = this->build_();
    if (this->sel_ >= 0 && this->sel_ < static_cast<int>(items.size()) && items[this->sel_].action)
      items[this->sel_].action();
  }

  // Right knob held: opens a locked Settings when it is selected in the main menu
  void hold_back() {
    if (!this->open_)
      return;
    this->touch_();
    if (this->page_ != Page::ROOT)
      return;
    auto items = this->build_();
    if (this->sel_ >= 0 && this->sel_ < static_cast<int>(items.size()) && items[this->sel_].label == "Settings")
      this->enter_(Page::SETTINGS);
  }

  // Short message over the menu, e.g. "Hold right button to open"
  void toast(const std::string &text, uint32_t ms = 2500) {
    this->toast_text_ = text;
    this->toast_until_ = (millis() + ms) | 1u;
  }

  void back() {
    if (!this->open_)
      return;
    this->touch_();
    this->toast_until_ = 0;
    if (this->stack_.empty()) {
      this->close();
      return;
    }
    const Frame f = this->stack_.back();
    this->stack_.pop_back();
    this->page_ = f.page;
    this->path_ = f.path;
    this->sel_ = f.sel;
    this->top_ = f.top;
    if (this->page_ == Page::STORAGE)
      this->load_dir_();
  }

  // Call regularly (e.g. every 0.5 s): idle close + sleep timer
  void tick() {
    if (this->open_ && millis() - this->last_input_ > IDLE_CLOSE_MS)
      this->close();
    if (this->sleep_until_ != 0 && !this->sleep_fading_ &&
        static_cast<int32_t>(millis() - (this->sleep_until_ - SLEEP_FADE_MS)) >= 0) {
      this->sleep_fading_ = true;
      if (this->sleep_fade)
        this->sleep_fade();
    }
    if (this->sleep_until_ != 0 && static_cast<int32_t>(millis() - this->sleep_until_) >= 0) {
      this->sleep_until_ = 0;
      this->sleep_fading_ = false;
      ESP_LOGI("yoto_menu", "Sleep timer finished: stopping playback");
      if (this->stop_playback)
        this->stop_playback();
    }
  }

  // Start (minutes > 0) or cancel (0) the sleep timer, e.g. from a card
  void set_sleep_minutes(int minutes) {
    this->sleep_until_ = minutes <= 0 ? 0 : (millis() + static_cast<uint32_t>(minutes) * 60000u) | 1u;
    this->sleep_fading_ = false;
    ESP_LOGI("yoto_menu", "Sleep timer: %d min", minutes);
    if (this->sleep_changed)
      this->sleep_changed();
  }

  uint32_t sleep_remaining_s() const {
    if (this->sleep_until_ == 0)
      return 0;
    const int32_t left = static_cast<int32_t>(this->sleep_until_ - millis());
    return left > 0 ? static_cast<uint32_t>(left) / 1000 : 0;
  }

  // ---- Drawing (whole screen, status bar included) --------------------------------
  void draw(Display &it, const yoto_ui::Theme &th, const yoto_ui::Fonts &f, int style, const yoto_ui::Status &st) {
    auto items = this->build_();
    const int n = static_cast<int>(items.size());
    const bool big = this->page_ == Page::ROOT || this->page_ == Page::STORAGE || this->page_ == Page::RADIO ||
                     this->page_ == Page::RADIO_GENRE || this->page_ == Page::BEDTIME || this->page_ == Page::NOISE ||
                     this->page_ == Page::SLEEP || this->page_ == Page::SETTINGS || this->page_ == Page::CONFIRM;
    this->style_ = big ? yoto_ui::resolve_style(style, th.id) : yoto_ui::STYLE_COMPACT;
    if (this->sel_ >= n)
      this->sel_ = std::max(0, n - 1);
    this->clamp_scroll_(n);
    it.fill(th.bg);
    const std::string title = this->title_();
    if (this->style_ == yoto_ui::STYLE_COMPACT) {
      yoto_ui::status_bar(it, th, f, st, th.status_ink, th.bg);
      yoto_ui::text(it, 120, 46, f.body, th.muted, th.bg, TextAlign::CENTER, yoto_ui::ellipsize(it, f.body, title, 220));
    } else {
      yoto_ui::status_bar(it, th, f, st, th.status_ink, th.bg, title);
    }
    if (n == 0) {
      yoto_ui::text(it, 120, 130, f.title, th.muted, th.bg, TextAlign::CENTER, "Empty");
    } else {
      switch (this->style_) {
      case yoto_ui::STYLE_TILES:
        this->draw_tiles_(it, th, f, items);
        break;
      case yoto_ui::STYLE_CAROUSEL:
        this->draw_carousel_(it, th, f, items);
        break;
      case yoto_ui::STYLE_LIST:
        this->draw_list_(it, th, f, items);
        break;
      default:
        this->draw_compact_(it, th, f, items);
        break;
      }
    }
    if (this->toast_until_ != 0 && static_cast<int32_t>(millis() - this->toast_until_) < 0) {
      auto lines = yoto_ui::wrap(it, f.body, this->toast_text_, 176, 2);
      const int h = lines.size() > 1 ? 86 : 66, y = 232 - h;
      yoto_ui::rrect(it, 17, y - 3, 206, h + 6, 25, th.bg);
      yoto_ui::rrect(it, 20, y, 200, h, 22, th.ink);
      yoto_ui::icon_at(it, 120, y + 20, f.icon_m, icon::lock, th.bg, th.ink);
      int ly = y + 46;
      for (auto &l : lines) {
        yoto_ui::text(it, 120, ly, f.body, th.bg, th.ink, TextAlign::CENTER, l);
        ly += 21;
      }
    } else {
      this->toast_until_ = 0;
    }
  }

 protected:
  struct Frame {
    Page page;
    std::string path;
    int sel;
    int top;
  };

  void touch_() { this->last_input_ = millis(); }

  void clamp_scroll_(int n) {
    if (this->style_ == yoto_ui::STYLE_TILES) {
      int row = this->sel_ / 2, top_row = this->top_ / 2;
      if (row < top_row)
        top_row = row;
      if (row > top_row + 1)
        top_row = row - 1;
      this->top_ = top_row * 2;
      return;
    }
    const int rows = this->style_ == yoto_ui::STYLE_LIST ? 4 : ROWS;
    if (this->sel_ < this->top_)
      this->top_ = this->sel_;
    if (this->sel_ >= this->top_ + rows)
      this->top_ = this->sel_ - rows + 1;
    this->top_ = std::max(0, std::min(this->top_, std::max(0, n - rows)));
  }

  // Label without the "> " action prefix (the big styles show an icon instead)
  static std::string plain_(const std::string &label) {
    return label.rfind("> ", 0) == 0 ? label.substr(2) : label;
  }
  static bool show_value_(const std::string &v) { return !v.empty() && v != ">"; }
  const char *icon_for_(const Item &item) const {
    if (item.icon != nullptr)
      return item.icon;
    switch (this->page_) {
      case Page::STORAGE:
        return item.value == ">" ? icon::folder : icon::music;
      case Page::RADIO:
      case Page::RADIO_GENRE:
        return item.value == ">" ? icon::folder : icon::radio;
      default:
        return icon::star;
    }
  }

  void draw_compact_(Display &it, const yoto_ui::Theme &th, const yoto_ui::Fonts &f, const std::vector<Item> &items) {
    const int n = static_cast<int>(items.size());
    const int radius = th.id == yoto_ui::CLASSIC ? 0 : 10;
    for (int i = this->top_; i < std::min(n, this->top_ + ROWS); i++) {
      const int y = LIST_Y + (i - this->top_) * ROW_H;
      const int cy = y + ROW_H / 2 - 1;
      const bool selected = i == this->sel_;
      const Item &item = items[i];
      const Color bg = selected ? th.hl : th.bg;
      if (selected)
        yoto_ui::rrect(it, 4, y, 228, ROW_H - 2, radius, th.hl);
      int value_w = 0;
      if (!item.value.empty()) {
        value_w = yoto_ui::text_w(it, f.body, item.value);
        yoto_ui::text(it, 226, cy, f.body, selected ? th.hl_ink : th.muted, bg, TextAlign::CENTER_RIGHT, item.value);
      }
      const int max_w = 226 - 10 - value_w - (value_w ? 8 : 0);
      const std::string label = this->fit_(it, f.title, item.label, max_w, selected);
      const Color fg = selected ? th.hl_ink : (item.action || this->page_ == Page::INFO ? th.ink : th.muted);
      yoto_ui::text(it, 10, cy, f.title, fg, bg, TextAlign::CENTER_LEFT, label);
    }
    if (n > ROWS) {
      const int track_h = ROWS * ROW_H - 4;
      const int bar_h = std::max(12, track_h * ROWS / n);
      const int bar_y = LIST_Y + (track_h - bar_h) * this->top_ / (n - ROWS);
      yoto_ui::rect(it, 234, LIST_Y, 3, track_h, th.dim);
      yoto_ui::rect(it, 234, bar_y, 3, bar_h, th.ink);
    }
  }

  void draw_list_(Display &it, const yoto_ui::Theme &th, const yoto_ui::Fonts &f, const std::vector<Item> &items) {
    const int n = static_cast<int>(items.size());
    int y = 36;
    for (int i = this->top_; i < n && y < 240; i++) {
      const Item &item = items[i];
      const Color tb = th.tile_bg(i);
      const std::string label = plain_(item.label);
      if (i != this->sel_) {
        const Color row = tb;
        yoto_ui::rrect(it, 12, y, 216, 30, 12, row);
        yoto_ui::icon_at(it, 30, y + 15, f.icon_s, this->icon_for_(item),
                         th.id == yoto_ui::BLOCKS ? th.on_accent : th.strong[i % 6], row);
        int vw = 0;
        if (show_value_(item.value)) {
          vw = yoto_ui::text_w(it, f.small, item.value) + 8;
          yoto_ui::text(it, 218, y + 15, f.small, th.tile_muted(), row, TextAlign::CENTER_RIGHT, item.value);
        }
        yoto_ui::text(it, 50, y + 15, f.body, th.tile_ink(), row, TextAlign::CENTER_LEFT,
                      yoto_ui::ellipsize(it, f.body, label, 168 - vw));
        y += 36;
      } else {
        yoto_ui::rbox(it, 11, y + 3, 218, 56, 18, tb, th.ring(), 3);
        yoto_ui::rrect(it, 22, y + 13, 36, 36, 11, th.icon_bg(i));
        yoto_ui::icon_at(it, 40, y + 31, f.icon_m, this->icon_for_(item), th.icon_fg(i), th.icon_bg(i));
        const bool val = show_value_(item.value);
        yoto_ui::text(it, 68, y + (val ? 22 : 31), f.title, th.tile_ink(), tb, TextAlign::CENTER_LEFT,
                      this->fit_(it, f.title, label, 154, true));
        if (val)
          yoto_ui::text(it, 68, y + 45, f.small, th.tile_muted(), tb, TextAlign::CENTER_LEFT,
                        yoto_ui::ellipsize(it, f.small, item.value, 154));
        y += 68;
      }
    }
  }

  void draw_tiles_(Display &it, const yoto_ui::Theme &th, const yoto_ui::Fonts &f, const std::vector<Item> &items) {
    const int n = static_cast<int>(items.size());
    for (int i = this->top_; i < std::min(n, this->top_ + 4); i++) {
      const Item &item = items[i];
      const int k = i - this->top_;
      const int x = (k % 2) ? 124 : 8, y = (k / 2) ? 140 : 38;
      const Color tb = th.tile_bg(i);
      if (i == this->sel_)
        yoto_ui::rbox(it, x, y, 108, 96, 22, tb, th.ring(), 3);
      else
        yoto_ui::rrect(it, x, y, 108, 96, 22, tb);
      yoto_ui::rrect(it, x + 12, y + 12, 38, 38, 12, th.icon_bg(i));
      yoto_ui::icon_at(it, x + 31, y + 31, f.icon_m, this->icon_for_(item), th.icon_fg(i), th.icon_bg(i));
      if (show_value_(item.value))
        yoto_ui::text(it, x + 98, y + 31, f.small, th.tile_muted(), tb, TextAlign::CENTER_RIGHT,
                      yoto_ui::ellipsize(it, f.small, item.value, 44));
      const std::string label = plain_(item.label);
      BaseFont *lf = f.body;
      size_t p0 = 0;
      while (p0 <= label.size()) {  // a word too wide for the tile: use the small font
        const size_t p1 = std::min(label.find(' ', p0), label.size());
        if (yoto_ui::text_w(it, f.body, label.substr(p0, p1 - p0)) > 90) {
          lf = f.small;
          break;
        }
        p0 = p1 + 1;
      }
      auto lines = yoto_ui::wrap(it, lf, label, 90, 2);
      int ly = lines.size() > 1 ? y + 63 : y + 74;
      for (auto &l : lines) {
        yoto_ui::text(it, x + 12, ly, lf, th.tile_ink(), tb, TextAlign::CENTER_LEFT, l);
        ly += 20;
      }
    }
    if (n > 4) {
      const int rows = (n + 1) / 2, track_h = 198;
      const int bar_h = std::max(16, track_h * 2 / rows);
      const int bar_y = 38 + (track_h - bar_h) * (this->top_ / 2) / std::max(1, rows - 2);
      yoto_ui::rect(it, 237, 38, 2, track_h, th.dim);
      yoto_ui::rect(it, 237, bar_y, 2, bar_h, th.ink);
    }
  }

  void draw_carousel_(Display &it, const yoto_ui::Theme &th, const yoto_ui::Fonts &f, const std::vector<Item> &items) {
    const int n = static_cast<int>(items.size());
    const int s = this->sel_;
    auto side = [&](int idx, int x) {
      if (idx < 0 || idx >= n)
        return;
      const Color tb = yoto_ui::mix(th.tile_bg(idx), th.bg, th.id == yoto_ui::BUBBLE ? 0.25f : 0.4f);
      const Color ib = yoto_ui::mix(th.icon_bg(idx), tb, 0.35f);
      yoto_ui::rrect(it, x, 62, 76, 100, 22, tb);
      yoto_ui::disc(it, x + 38, 112, 22, ib);
      yoto_ui::icon_at(it, x + 38, 112, f.icon_m, this->icon_for_(items[idx]), yoto_ui::mix(th.icon_fg(idx), ib, 0.3f), ib);
    };
    side(s - 1, -42);
    side(s + 1, 206);
    const Item &cur = items[s];
    const Color tb = th.tile_bg(s);
    if (th.id == yoto_ui::NIGHT)
      yoto_ui::rrect(it, 55, 37, 130, 140, 36, yoto_ui::mix(th.accent, th.bg, 0.65f));
    yoto_ui::rbox(it, 62, 44, 116, 126, 30, tb, th.ring(), 3);
    yoto_ui::disc(it, 120, 107, 38, th.icon_bg(s));
    yoto_ui::icon_at(it, 120, 107, f.icon_l, this->icon_for_(cur), th.icon_fg(s), th.icon_bg(s));
    yoto_ui::text(it, 120, 192, f.title, th.ink, th.bg, TextAlign::CENTER,
                  this->fit_(it, f.title, plain_(cur.label), 224, true));
    if (show_value_(cur.value))
      yoto_ui::text(it, 120, 214, f.small, th.muted, th.bg, TextAlign::CENTER, cur.value);
    if (n <= 9) {
      const int w = (n - 1) * 12 + 18;
      int x = 120 - w / 2;
      for (int i = 0; i < n; i++) {
        if (i == s) {
          yoto_ui::rrect(it, x, 229, 18, 8, 4, th.accent);
          x += 24;
        } else {
          yoto_ui::disc(it, x + 4, 232, 3, th.dim);
          x += 12;
        }
      }
    } else {
      char buf[32];
      snprintf(buf, sizeof(buf), "%d / %d", s + 1, n);
      yoto_ui::text(it, 120, 232, f.small, th.muted, th.bg, TextAlign::CENTER, buf);
    }
  }

  void enter_(Page p, const std::string &path = "") {
    this->stack_.push_back({this->page_, this->path_, this->sel_, this->top_});
    this->toast_until_ = 0;
    this->page_ = p;
    this->path_ = path;
    this->sel_ = 0;
    this->top_ = 0;
    if (p == Page::STORAGE)
      this->load_dir_();
    if (p == Page::RADIO) {
      this->stations_.clear();
      if (this->list_stations)
        this->list_stations(this->stations_);
    }
  }

  void load_dir_() {
    this->entries_.clear();
    if (this->list_dir)
      this->list_dir(this->path_.empty() ? "/" : this->path_, this->entries_);
  }

  void confirm_(const std::string &title, const std::string &yes_label, std::function<void()> action) {
    this->confirm_title_ = title;
    this->confirm_yes_ = yes_label;
    this->confirm_action_ = std::move(action);
    this->enter_(Page::CONFIRM);
  }

  Item station_item_(const Station &st) {
    const std::string name = st.name, url = st.url;
    return {name, "", [this, name, url] {
              if (this->play_radio)
                this->play_radio(name, url);
              this->close();
            }};
  }

  static std::string join_(const std::string &dir, const std::string &name) {
    return (dir.empty() || dir == "/" ? "" : dir) + "/" + name;
  }

  static std::string on_off_(bool b) { return b ? "On" : "Off"; }

  static std::string minutes_(float m, const char *zero) {
    if (!(m > 0))
      return zero;
    char buf[16];
    snprintf(buf, sizeof(buf), "%d min", static_cast<int>(m + 0.5f));
    return buf;
  }

  // Next value in a cycle list after the current one (wraps around)
  static float cycle_(float current, const std::vector<float> &values) {
    for (float v : values) {
      if (v > current + 0.001f)
        return v;
    }
    return values.front();
  }

  std::string title_() const {
    switch (this->page_) {
      case Page::ROOT:
        return "Menu";
      case Page::STORAGE: {
        if (this->path_.empty() || this->path_ == "/")
          return "Library";
        return this->path_.substr(this->path_.rfind('/') + 1);
      }
      case Page::LINK:
        return "Link a card";
      case Page::RADIO:
        return "Radio";
      case Page::RADIO_GENRE:
        return this->path_;
      case Page::BEDTIME:
        return "Bedtime";
      case Page::NOISE:
        return "Sleep sounds";
      case Page::SLEEP:
        return "Sleep timer";
      case Page::SETTINGS:
        return "Settings";
      case Page::SOUND:
        return "Sound";
      case Page::SCREEN:
        return "Screen";
      case Page::CONNECTIONS:
        return "Connections";
      case Page::CARDS:
        return "Cards";
      case Page::POWER:
        return "Power";
      case Page::INFO:
        return "Info";
      case Page::CONFIRM:
        return this->confirm_title_;
    }
    return "";
  }

  // Fit text into max_w pixels: truncate with "...", or scroll when selected
  std::string fit_(Display &it, BaseFont *font, const std::string &s, int max_w, bool scroll) const {
    auto width = [&](const std::string &t) {
      int x1, y1, w, h;
      it.get_text_bounds(0, 0, t.c_str(), font, TextAlign::TOP_LEFT, &x1, &y1, &w, &h);
      return w;
    };
    if (max_w <= 0 || width(s) <= max_w)
      return s;
    std::string t;
    if (scroll) {
      const size_t off = (millis() / 300) % (s.size() + 4);
      const std::string loop = s + "    " + s;
      t = loop.substr(off);
    } else {
      t = s;
    }
    const char *ellipsis = scroll ? "" : "...";
    while (t.size() > 1 && width(t + ellipsis) > max_w)
      t.pop_back();
    return t + ellipsis;
  }

  std::vector<Item> build_() {
    std::vector<Item> v;
    switch (this->page_) {
      case Page::ROOT: {
        v.push_back({"Library", ">", [this] { this->enter_(Page::STORAGE, "/"); }, icon::folder_music});
        v.push_back({"Radio", ">", [this] { this->enter_(Page::RADIO); }, icon::radio});
        v.push_back({"Bedtime", ">", [this] { this->enter_(Page::BEDTIME); }, icon::night});
        v.push_back({"Toothbrush", "", [this] {
                       if (this->start_toothbrush)
                         this->start_toothbrush();
                       this->close();
                     }, icon::toothbrush});
        const bool locked = this->settings_locked && this->settings_locked();
        v.push_back({"Settings", ">", [this, locked] {
                       if (locked)
                         this->toast("Hold right button to open");
                       else
                         this->enter_(Page::SETTINGS);
                     }, locked ? icon::lock : icon::cog});
        break;
      }

      case Page::BEDTIME: {
        v.push_back({"Sleep sounds", ">", [this] { this->enter_(Page::NOISE); }, icon::waves});
        std::string sleep = "Off";
        if (const uint32_t s = this->sleep_remaining_s()) {
          char buf[16];
          snprintf(buf, sizeof(buf), "%u min", static_cast<unsigned>((s + 59) / 60));
          sleep = buf;
        }
        v.push_back({"Sleep timer", sleep, [this] { this->enter_(Page::SLEEP); }, icon::timer});
        const bool wc = this->wake_clock && this->wake_clock();
        v.push_back({"Wake clock", on_off_(wc), [this, wc] {
                       if (this->set_wake_clock)
                         this->set_wake_clock(!wc);
                     }, icon::sun});
        const bool na = this->night_auto && this->night_auto();
        v.push_back({"Night mode", na ? "Auto" : "Off", [this, na] {
                       if (this->set_night_auto)
                         this->set_night_auto(!na);
                     }, icon::moon});
        break;
      }

      case Page::STORAGE: {
        const std::string dir = this->path_.empty() ? "/" : this->path_;
        bool has_audio = false;
        for (const auto &e : this->entries_)
          has_audio |= !e.is_dir && esphome::yoto_storage::YotoStorage::is_audio_file(e.name);
        if (has_audio) {
          const bool resume = this->has_resume && this->has_resume(dir);
          v.push_back({resume ? "> Resume" : "> Play this folder", "", [this, dir] {
                         if (this->play_storage)
                           this->play_storage(dir);
                         this->close();
                       }, icon::play});
          if (resume) {
            v.push_back({"> Play from start", "", [this, dir] {
                           if (this->play_storage)
                             this->play_storage(dir + "?from_start");
                           this->close();
                         }, icon::restart});
          }
          v.push_back({"> Link a card", "", [this, dir] {
                         this->enter_(Page::LINK);
                         this->link_target_ = dir;
                       }, icon::card});
        }
        for (const auto &e : this->entries_) {
          const std::string full = join_(dir, e.name);
          if (e.is_dir) {
            v.push_back({e.name, ">", [this, full] { this->enter_(Page::STORAGE, full); }});
          } else if (esphome::yoto_storage::YotoStorage::is_audio_file(e.name)) {
            v.push_back({e.name, "", [this, full] {
                           if (this->play_storage)
                             this->play_storage(full);
                           this->close();
                         }});
          } else {
            v.push_back({e.name, "", nullptr, icon::file_});  // shown, not playable
          }
        }
        break;
      }

      case Page::LINK: {
        const std::string &t = this->link_target_;
        const std::string name = t == "/" ? std::string("Library") : t.substr(t.rfind('/') + 1);
        v.push_back({"Scan a card now", "", nullptr});
        v.push_back({name, "", nullptr});
        v.push_back({"Cancel", "", [this] {
                       this->link_target_.clear();
                       this->back();
                     }});
        break;
      }

      case Page::RADIO: {
        if (this->stations_.empty()) {
          v.push_back({"No stations.txt", "", nullptr});
          v.push_back({"Add one in the file manager", "", nullptr});
          break;
        }
        // Genres (in file order) as submenus; stations without a genre listed after them
        std::vector<std::string> genres;
        for (const auto &st : this->stations_) {
          if (!st.genre.empty() && std::find(genres.begin(), genres.end(), st.genre) == genres.end())
            genres.push_back(st.genre);
        }
        for (const auto &g : genres)
          v.push_back({g, ">", [this, g] { this->enter_(Page::RADIO_GENRE, g); }});
        for (const auto &st : this->stations_) {
          if (st.genre.empty())
            v.push_back(this->station_item_(st));
        }
        break;
      }

      case Page::RADIO_GENRE: {
        for (const auto &st : this->stations_) {
          if (st.genre == this->path_)
            v.push_back(this->station_item_(st));
        }
        break;
      }

      case Page::NOISE: {
        static const char *const NOISES[3][2] = {
            {"Brown noise", "noise://brown"}, {"Pink noise", "noise://pink"}, {"White noise", "noise://white"}};
        static const char *const NOISE_ICONS[3] = {icon::waves, icon::sine, icon::wind};
        for (int k = 0; k < 3; k++) {
          const std::string uri = NOISES[k][1];
          v.push_back({NOISES[k][0], "", [this, uri] {
                         if (this->play_uri)
                           this->play_uri(uri);
                         this->close();
                       }, NOISE_ICONS[k]});
        }
        break;
      }

      case Page::SLEEP: {
        const uint32_t remaining = this->sleep_remaining_s();
        for (int m : {0, 15, 30, 45, 60}) {
          std::string label = m == 0 ? std::string("Off") : std::to_string(m) + " min";
          const bool current = (m == 0 && remaining == 0);
          v.push_back({label, current ? "*" : "", [this, m] {
                         this->set_sleep_minutes(m);
                         this->back();
                       }, m == 0 ? icon::sleep_off : icon::timer});
        }
        break;
      }

      case Page::SETTINGS: {
        v.push_back({"Sound", ">", [this] { this->enter_(Page::SOUND); }, icon::volume});
        v.push_back({"Screen", ">", [this] { this->enter_(Page::SCREEN); }, icon::monitor});
        v.push_back({"Connections", ">", [this] { this->enter_(Page::CONNECTIONS); }, icon::wifi_4});
        v.push_back({"Cards", ">", [this] { this->enter_(Page::CARDS); }, icon::card});
        v.push_back({"Power", ">", [this] { this->enter_(Page::POWER); }, icon::power});
        v.push_back({"Info", ">", [this] { this->enter_(Page::INFO); }, icon::info});
        break;
      }

      case Page::SOUND: {
        const float mv = this->max_volume ? this->max_volume() : 1.0f;
        char mvs[8];
        snprintf(mvs, sizeof(mvs), "%d%%", static_cast<int>(mv * 100.0f + 0.5f));
        v.push_back({"Max volume", mvs, [this, mv] {
                       if (this->set_max_volume)
                         this->set_max_volume(cycle_(mv, {0.4f, 0.5f, 0.6f, 0.7f, 0.8f, 0.9f, 1.0f}));
                     }});
        const bool hb = this->hp_boost && this->hp_boost();
        v.push_back({"Headphone boost", on_off_(hb), [this, hb] {
                       if (this->set_hp_boost)
                         this->set_hp_boost(!hb);
                     }});
        break;
      }

      case Page::SCREEN: {
        const float br = this->brightness ? this->brightness() : 1.0f;
        char pct[8];
        snprintf(pct, sizeof(pct), "%d%%", static_cast<int>(br * 100.0f + 0.5f));
        v.push_back({"Brightness", pct, [this, br] {
                       if (this->set_brightness)
                         this->set_brightness(cycle_(br, {0.25f, 0.5f, 0.75f, 1.0f}));
                     }});
        const float st = this->screen_timeout ? this->screen_timeout() : 0;
        v.push_back({"Screen timeout", minutes_(st, "Never"), [this, st] {
                       if (this->set_screen_timeout)
                         this->set_screen_timeout(cycle_(st, {0, 1, 2, 5, 10}));
                     }});
        static const char *const THEMES[] = {"Bubble", "Night Sky", "Color Blocks", "Classic"};
        const int th = this->theme ? this->theme() : 0;
        v.push_back({"Theme", THEMES[(th >= 0 && th < 4) ? th : 0], [this, th] {
                       if (this->set_theme)
                         this->set_theme((th + 1) % 4);
                     }});
        static const char *const STYLES[] = {"Auto", "Tiles", "Carousel", "List", "Compact"};
        const int ms = this->menu_style ? this->menu_style() : 0;
        v.push_back({"Menu style", STYLES[(ms >= 0 && ms < 5) ? ms : 0], [this, ms] {
                       if (this->set_menu_style)
                         this->set_menu_style((ms + 1) % 5);
                     }});
        static const char *const CLOCKS[] = {"Digital", "Analog", "Minimal"};
        const int cs = this->clock_style ? this->clock_style() : 0;
        v.push_back({"Clock style", CLOCKS[(cs >= 0 && cs < 3) ? cs : 0], [this, cs] {
                       if (this->set_clock_style)
                         this->set_clock_style((cs + 1) % 3);
                     }});
        const bool lk = this->settings_locked && this->settings_locked();
        v.push_back({"Settings lock", on_off_(lk), [this, lk] {
                       if (this->set_settings_lock)
                         this->set_settings_lock(!lk);
                     }});
        break;
      }

      case Page::CONNECTIONS: {
        const bool wf = !this->wifi_on || this->wifi_on();
        v.push_back({"Wi-Fi", on_off_(wf), [this, wf] {
                       if (!this->set_wifi)
                         return;
                       if (wf)
                         this->confirm_("Turn Wi-Fi off?", "Yes, Wi-Fi off", [this] {
                           this->set_wifi(false);
                           this->back();
                         });
                       else
                         this->set_wifi(true);
                     }});
        const bool on = this->bt_enabled && this->bt_enabled();
        v.push_back({"Bluetooth", on_off_(on), [this, on] {
                       if (this->set_bt)
                         this->set_bt(!on);
                     }});
        v.push_back({"Pair a device", "", [this] {
                       if (this->bt_pair)
                         this->bt_pair();
                       this->close();  // show the pairing screen
                     }});
        const bool away = this->away_mode && this->away_mode();
        v.push_back({"Bluetooth when away", on_off_(away), [this, away] {
                       if (this->set_away)
                         this->set_away(!away);
                     }});
        break;
      }

      case Page::CARDS: {
        const int cm = this->card_mode ? this->card_mode() : 0;
        v.push_back({"Offline cards", cm == 1 ? "No Wi-Fi only" : "Always", [this, cm] {
                       if (this->set_card_mode)
                         this->set_card_mode(cm == 1 ? 0 : 1);
                     }});
        static const char *const REMOVED[] = {"Keep playing", "Pause", "Stop"};
        const int cr = this->card_removed ? this->card_removed() : 0;
        v.push_back({"Card removed", REMOVED[(cr >= 0 && cr < 3) ? cr : 0], [this, cr] {
                       if (this->set_card_removed)
                         this->set_card_removed((cr + 1) % 3);
                     }});
        break;
      }

      case Page::POWER: {
        const float ao = this->auto_off ? this->auto_off() : 0;
        v.push_back({"Auto power-off", minutes_(ao, "Never"), [this, ao] {
                       if (this->set_auto_off)
                         this->set_auto_off(cycle_(ao, {0, 5, 10, 15, 30, 60}));
                     }});
        v.push_back({"Restart", "", [this] {
                       this->confirm_("Restart?", "Yes, restart", [this] {
                         if (this->restart)
                           this->restart();
                       });
                     }, icon::restart});
        v.push_back({"Power off", "", [this] {
                       this->confirm_("Power off?", "Yes, power off", [this] {
                         this->close();
                         if (this->power_off)
                           this->power_off();
                       });
                     }, icon::power});
        break;
      }

      case Page::INFO: {
        if (this->info) {
          for (auto &kv : this->info())
            v.push_back({kv.first, kv.second, nullptr});
        }
        if (const uint32_t s = this->sleep_remaining_s()) {
          char buf[16];
          snprintf(buf, sizeof(buf), "%u:%02u", static_cast<unsigned>(s / 60), static_cast<unsigned>(s % 60));
          v.push_back({"Sleep timer", buf, nullptr});
        }
        break;
      }

      case Page::CONFIRM: {
        v.push_back({"Cancel", "", [this] { this->back(); }, icon::back});
        v.push_back({this->confirm_yes_, "", [this] {
                       auto action = this->confirm_action_;
                       if (action)
                         action();
                     }, icon::check});
        break;
      }
    }
    return v;
  }

  bool open_{false};
  Page page_{Page::ROOT};
  std::string path_;
  int sel_{0};
  int top_{0};
  std::vector<Frame> stack_;
  std::vector<DirEntry> entries_;
  std::vector<Station> stations_;
  uint32_t last_input_{0};
  uint32_t sleep_until_{0};
  bool sleep_fading_{false};

  int style_{yoto_ui::STYLE_COMPACT};

  std::string link_target_;
  std::string toast_text_;
  uint32_t toast_until_{0};
  std::string confirm_title_, confirm_yes_;
  std::function<void()> confirm_action_;
};

inline Menu menu;  // single global instance used from YAML lambdas

}  // namespace yoto_menu
