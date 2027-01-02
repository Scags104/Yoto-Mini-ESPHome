#pragma once
// Screen themes for the Yoto Mini: Bubble, Night Sky and Color Blocks.
// Drawing helpers plus one function per screen. The display lambda in the device YAML
// gathers the state into the small structs below and calls these; Classic (the original
// look) is still drawn by the YAML itself.

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <string>
#include <vector>

#include "esphome/components/display/display.h"

namespace yoto_ui {

using esphome::Color;
using esphome::display::BaseFont;
using esphome::display::BaseImage;
using esphome::display::Display;
using esphome::display::TextAlign;

enum ThemeId : uint8_t { BUBBLE = 0, NIGHT = 1, BLOCKS = 2, CLASSIC = 3 };
enum MenuStyle : uint8_t { STYLE_AUTO = 0, STYLE_TILES = 1, STYLE_CAROUSEL = 2, STYLE_LIST = 3, STYLE_COMPACT = 4 };

// Material Design Icons code points (font "icon_*" in the YAML carries exactly these)
namespace icon {
inline constexpr const char *bluetooth = "\U000F00AF";
inline constexpr const char *bluetooth_connect = "\U000F00B1";
inline constexpr const char *bluetooth_off = "\U000F00B2";
inline constexpr const char *folder_music = "\U000F1359";
inline constexpr const char *folder = "\U000F024B";
inline constexpr const char *radio = "\U000F0439";
inline constexpr const char *toothbrush = "\U000F112A";
inline constexpr const char *tooth = "\U000F08C3";
inline constexpr const char *night = "\U000F0594";
inline constexpr const char *sleep = "\U000F04B2";
inline constexpr const char *sleep_off = "\U000F04B3";
inline constexpr const char *timer = "\U000F051B";
inline constexpr const char *cog = "\U000F0493";
inline constexpr const char *info = "\U000F02FD";
inline constexpr const char *power = "\U000F0425";
inline constexpr const char *restart = "\U000F0709";
inline constexpr const char *play = "\U000F040A";
inline constexpr const char *pause = "\U000F03E4";
inline constexpr const char *music = "\U000F0387";
inline constexpr const char *file_ = "\U000F0224";
inline constexpr const char *card = "\U000F0639";
inline constexpr const char *waves = "\U000F078D";
inline constexpr const char *sine = "\U000F095B";
inline constexpr const char *wind = "\U000F059D";
inline constexpr const char *check = "\U000F0E1E";
inline constexpr const char *close = "\U000F1398";
inline constexpr const char *back = "\U000F004D";
inline constexpr const char *sun = "\U000F0599";
inline constexpr const char *moon = "\U000F0F65";
inline constexpr const char *headphones = "\U000F02CB";
inline constexpr const char *wifi_1 = "\U000F091F";
inline constexpr const char *wifi_2 = "\U000F0922";
inline constexpr const char *wifi_3 = "\U000F0925";
inline constexpr const char *wifi_4 = "\U000F0928";
inline constexpr const char *wifi_off = "\U000F092E";
inline constexpr const char *battery = "\U000F0079";
inline constexpr const char *battery_charging = "\U000F0084";
inline constexpr const char *star = "\U000F0AE2";
inline constexpr const char *lock = "\U000F033E";
inline constexpr const char *volume = "\U000F057E";
inline constexpr const char *monitor = "\U000F0379";
}  // namespace icon

inline Color hex(uint32_t v) { return Color(uint8_t((v >> 16) & 0xFF), uint8_t((v >> 8) & 0xFF), uint8_t(v & 0xFF)); }

inline Color mix(Color a, Color b, float t) {
  auto m = [t](uint8_t x, uint8_t y) { return uint8_t(lroundf(x + (float(y) - float(x)) * t)); };
  return Color(m(a.r, b.r), m(a.g, b.g), m(a.b, b.b));
}

struct Theme {
  ThemeId id{BUBBLE};
  Color bg, surface, surface2, ink, muted, dim, accent, accent2, good, warn, bad, on_accent;
  Color hl, hl_ink;   // compact list selection
  Color soft[6];      // pastel / base tile colours
  Color strong[6];    // icon / bold colours
  Color status_ink;   // status bar icons and text

  Color tile_bg(int i) const {
    const int k = ((i % 6) + 6) % 6;
    switch (this->id) {
      case BUBBLE: return this->soft[k];
      case BLOCKS: return this->strong[k];
      default: return this->surface;
    }
  }
  Color tile_ink() const { return this->id == BLOCKS ? this->on_accent : this->ink; }
  Color tile_muted() const { return this->id == BLOCKS ? mix(this->on_accent, this->strong[0], 0.35f) : this->muted; }
  Color icon_bg(int i) const {
    const int k = ((i % 6) + 6) % 6;
    switch (this->id) {
      case BLOCKS: return this->on_accent;
      case CLASSIC: return this->hl;
      default: return this->strong[k];
    }
  }
  Color icon_fg(int i) const {
    const int k = ((i % 6) + 6) % 6;
    switch (this->id) {
      case BUBBLE: return Color(255, 255, 255);
      case NIGHT: return this->bg;
      case BLOCKS: return this->strong[k];
      default: return this->ink;
    }
  }
  Color ring() const {
    switch (this->id) {
      case BUBBLE: return this->ink;
      case NIGHT: return this->accent;
      case BLOCKS: return Color(255, 255, 255);
      default: return this->accent;
    }
  }
};

inline Theme make_theme(int id) {
  Theme t;
  switch (id) {
    case NIGHT: {
      t.id = NIGHT;
      t.bg = hex(0x101538); t.surface = hex(0x242C66); t.surface2 = hex(0x1A2150);
      t.ink = hex(0xF3F1FF); t.muted = hex(0xB9B3FF); t.dim = hex(0x424B8F);
      t.accent = hex(0xA78BFA); t.accent2 = hex(0xFFB38A); t.good = hex(0x7EE0C3);
      t.warn = hex(0xFFB38A); t.bad = hex(0xFF7A8A); t.on_accent = hex(0x101538);
      t.hl = hex(0x2B2F78); t.hl_ink = hex(0xF3F1FF); t.status_ink = hex(0xB9B3FF);
      const uint32_t s[6] = {0xA78BFA, 0xFFB38A, 0x7EE0C3, 0x8EC5FF, 0xFFE6A8, 0xF9A8D4};
      for (int i = 0; i < 6; i++) t.soft[i] = t.surface, t.strong[i] = hex(s[i]);
      break;
    }
    case BLOCKS: {
      t.id = BLOCKS;
      t.bg = hex(0x1E1B4B); t.surface = hex(0x2B2870); t.surface2 = hex(0x2B2870);
      t.ink = hex(0xFFFFFF); t.muted = hex(0xB9B6E8); t.dim = hex(0x3A3680);
      t.accent = hex(0xFFC542); t.accent2 = hex(0x4DA8FF); t.good = hex(0x3CC9A0);
      t.warn = hex(0xFFC542); t.bad = hex(0xFF7A59); t.on_accent = hex(0x1E1B4B);
      t.hl = hex(0xFFC542); t.hl_ink = hex(0x1E1B4B); t.status_ink = hex(0xFFFFFF);
      const uint32_t s[6] = {0x3CC9A0, 0x4DA8FF, 0xFFC542, 0xFF7A59, 0xA99CF5, 0xFF8FC7};
      for (int i = 0; i < 6; i++) t.soft[i] = hex(s[i]), t.strong[i] = hex(s[i]);
      break;
    }
    case CLASSIC: {
      t.id = CLASSIC;
      t.bg = Color(0, 0, 0); t.surface = Color(40, 40, 40); t.surface2 = Color(28, 28, 28);
      t.ink = Color(255, 255, 255); t.muted = Color(150, 150, 150); t.dim = Color(70, 70, 70);
      t.accent = Color(70, 150, 240); t.accent2 = Color(245, 170, 40); t.good = Color(60, 200, 90);
      t.warn = Color(245, 170, 40); t.bad = Color(225, 60, 60); t.on_accent = Color(255, 255, 255);
      t.hl = Color(30, 90, 170); t.hl_ink = Color(255, 255, 255); t.status_ink = Color(255, 255, 255);
      for (int i = 0; i < 6; i++) t.soft[i] = t.surface, t.strong[i] = t.accent;
      break;
    }
    default: {
      t.id = BUBBLE;
      t.bg = hex(0xFFF6EA); t.surface = hex(0xFFFFFF); t.surface2 = hex(0xF6EADB);
      t.ink = hex(0x2B2350); t.muted = hex(0x6B6392); t.dim = hex(0xE4DCEC);
      t.accent = hex(0xFF7A59); t.accent2 = hex(0x4DA8FF); t.good = hex(0x3CC9A0);
      t.warn = hex(0xFFB020); t.bad = hex(0xE8505B); t.on_accent = hex(0xFFFFFF);
      t.hl = hex(0x2B2350); t.hl_ink = hex(0xFFFFFF); t.status_ink = hex(0x2B2350);
      const uint32_t p[6] = {0xFFE0D6, 0xD3F2E7, 0xDCEBFF, 0xFFEDBD, 0xE6E0FF, 0xFFDDEB};
      const uint32_t s[6] = {0xFF7A59, 0x3CC9A0, 0x4DA8FF, 0xFFB020, 0x7C6CF0, 0xF0609E};
      for (int i = 0; i < 6; i++) t.soft[i] = hex(p[i]), t.strong[i] = hex(s[i]);
      break;
    }
  }
  return t;
}

// The menu style "Auto" follows the theme
inline int resolve_style(int style, ThemeId theme) {
  if (style != STYLE_AUTO) return style;
  switch (theme) {
    case BUBBLE: return STYLE_TILES;
    case NIGHT: return STYLE_CAROUSEL;
    case BLOCKS: return STYLE_LIST;
    default: return STYLE_COMPACT;
  }
}

struct Fonts {
  BaseFont *clock{nullptr};   // digits only
  BaseFont *large{nullptr};   // digits and % only
  BaseFont *title{nullptr};
  BaseFont *body{nullptr};
  BaseFont *small{nullptr};
  BaseFont *icon_s{nullptr};  // 20 px icons
  BaseFont *icon_m{nullptr};  // 30 px icons
  BaseFont *icon_l{nullptr};  // 48 px icons
};

struct Status {
  int battery{-1};
  bool charging{false};
  int wifi_bars{0};  // 0 = offline, 1..4
  bool bt_on{false}, bt_conn{false}, headphones{false};
};

struct Clock {
  bool valid{false};
  int hour{0}, minute{0}, second{0};
  std::string day;   // "Saturday"
  std::string date;  // "2 January"
  int h12() const { return (this->hour % 12) == 0 ? 12 : this->hour % 12; }
  const char *ampm() const { return this->hour >= 12 ? "pm" : "am"; }
  std::string hm() const {
    char b[16];
    snprintf(b, sizeof(b), "%d:%02d", this->h12(), this->minute);
    return b;
  }
  std::string greeting() const {
    if (this->hour < 12) return "Good morning";
    if (this->hour < 17) return "Good afternoon";
    return "Good evening";
  }
};

struct HomeInfo {
  std::string bedtime;  // "19:00"
  std::string wake;     // "7:00"
  bool wake_on{false};
  uint32_t sleep_left_s{0};
};

struct NowPlaying {
  std::string title, sub, source;
  bool paused{false};
  BaseImage *art{nullptr};
  int track{0}, tracks{0};
};

// ---- Drawing helpers ------------------------------------------------------------

// ---- Fast fills -------------------------------------------------------------------
// The display's own rectangles and circles write one pixel at a time through a virtual
// call, which makes a full-screen theme take 200-300 ms and stalls the main loop (and the
// polled buttons). These write whole rows with draw_pixels_at(), which the buffered
// mipi_spi driver copies straight into its frame buffer.

static constexpr int SCREEN_W = 240, SCREEN_H = 240;

inline void span(Display &it, int x, int y, int w, Color c) {
  if (y < 0 || y >= SCREEN_H) return;
  if (x < 0) {
    w += x;
    x = 0;
  }
  if (x + w > SCREEN_W) w = SCREEN_W - x;
  if (w <= 0) return;
  static uint8_t row[SCREEN_W * 2];
  static uint32_t row_colour = 0xFFFFFFFF;
  static int row_len = 0;
  const uint16_t v = uint16_t(((c.r & 0xF8) << 8) | ((c.g & 0xFC) << 3) | (c.b >> 3));
  if (v != row_colour) {
    row_colour = v;
    row_len = 0;
  }
  for (; row_len < w; row_len++) {
    row[row_len * 2] = uint8_t(v >> 8);
    row[row_len * 2 + 1] = uint8_t(v & 0xFF);
  }
  it.draw_pixels_at(x, y, w, 1, row, esphome::display::COLOR_BITNESS_565, true);
}

inline void rect(Display &it, int x, int y, int w, int h, Color c) {
  const int y0 = std::max(0, y), y1 = std::min(SCREEN_H, y + h);
  for (int yy = y0; yy < y1; yy++) span(it, x, yy, w, c);
}

inline void disc(Display &it, int cx, int cy, int r, Color c) {
  if (r < 0) return;
  const int y0 = std::max(-r, -cy), y1 = std::min(r, SCREEN_H - 1 - cy);
  for (int dy = y0; dy <= y1; dy++) {
    const int half = int(sqrtf(float(r * r + r - dy * dy)));
    span(it, cx - half, cy + dy, 2 * half + 1, c);
  }
}


inline void rrect(Display &it, int x, int y, int w, int h, int r, Color c) {
  if (w <= 0 || h <= 0) return;
  r = std::max(0, std::min(r, std::min(w, h) / 2));
  if (r == 0) {
    rect(it, x, y, w, h, c);
    return;
  }
  rect(it, x + r, y, w - 2 * r, h, c);
  rect(it, x, y + r, r, h - 2 * r, c);
  rect(it, x + w - r, y + r, r, h - 2 * r, c);
  disc(it, x + r, y + r, r, c);
  disc(it, x + w - 1 - r, y + r, r, c);
  disc(it, x + r, y + h - 1 - r, r, c);
  disc(it, x + w - 1 - r, y + h - 1 - r, r, c);
}

// Rounded box with a border of width bw
inline void rbox(Display &it, int x, int y, int w, int h, int r, Color fill, Color border, int bw) {
  if (bw > 0) rrect(it, x - bw, y - bw, w + 2 * bw, h + 2 * bw, r + bw, border);
  rrect(it, x, y, w, h, r, fill);
}

// Thick arc with round ends. Angles in degrees, clockwise from 12 o'clock.
inline void arc(Display &it, int cx, int cy, int r, int th, float a0, float a1, Color c) {
  if (a1 < a0) return;
  const float rad = 3.14159265f / 180.0f;
  const int rc = std::max(1, th / 2);
  const float step = std::max(0.6f, (rc * 0.7f) / (r * rad));
  for (float a = a0;; a += step) {
    if (a > a1) a = a1;
    disc(it, cx + lroundf(r * sinf(a * rad)), cy - lroundf(r * cosf(a * rad)), rc, c);
    if (a >= a1) break;
  }
}

inline void thick_line(Display &it, int x0, int y0, int x1, int y1, int w, Color c) {
  const float len = std::max(1.0f, hypotf(float(x1 - x0), float(y1 - y0)));
  const int rc = std::max(1, w / 2);
  const int n = std::max(1, int(len / std::max(1.0f, rc * 0.7f)));
  for (int i = 0; i <= n; i++)
    disc(it, x0 + (x1 - x0) * i / n, y0 + (y1 - y0) * i / n, rc, c);
}

// Paint everything in the box (x, y, w, h) that lies outside the circle with colour bg
inline void mask_circle(Display &it, int cx, int cy, int r, int x, int y, int w, int h, Color bg) {
  for (int yy = y; yy < y + h; yy++) {
    const int dy = yy - cy;
    if (dy * dy > r * r) {
      rect(it, x, yy, w, 1, bg);
      continue;
    }
    const int half = int(sqrtf(float(r * r - dy * dy)));
    const int l = cx - half, rr = cx + half;
    if (l > x) rect(it, x, yy, l - x, 1, bg);
    if (rr + 1 < x + w) rect(it, rr + 1, yy, x + w - rr - 1, 1, bg);
  }
}

// Round off the corners of the box (x, y, w, h) with colour bg
inline void mask_corners(Display &it, int x, int y, int w, int h, int r, Color bg) {
  r = std::min(r, std::min(w, h) / 2);
  for (int i = 0; i < r; i++) {
    const float d = float(r - i) - 0.5f;
    const int inset = r - int(sqrtf(std::max(0.0f, float(r * r) - d * d)));
    if (inset <= 0) continue;
    rect(it, x, y + i, inset, 1, bg);
    rect(it, x + w - inset, y + i, inset, 1, bg);
    rect(it, x, y + h - 1 - i, inset, 1, bg);
    rect(it, x + w - inset, y + h - 1 - i, inset, 1, bg);
  }
}

inline int text_w(Display &it, BaseFont *f, const std::string &s) {
  if (s.empty() || f == nullptr) return 0;
  int x1, y1, w, h;
  it.get_text_bounds(0, 0, s.c_str(), f, TextAlign::TOP_LEFT, &x1, &y1, &w, &h);
  return w;
}

// Cut s to max_w pixels, ending in "..." when cut
inline std::string ellipsize(Display &it, BaseFont *f, const std::string &s, int max_w) {
  if (max_w <= 0 || text_w(it, f, s) <= max_w) return s;
  std::string t = s;
  while (t.size() > 1 && text_w(it, f, t + "...") > max_w) {
    t.pop_back();
    while (!t.empty() && (static_cast<uint8_t>(t.back()) & 0xC0) == 0x80) t.pop_back();  // whole UTF-8 chars
  }
  while (!t.empty() && t.back() == ' ') t.pop_back();
  return t + "...";
}

// Word-wrap s into at most max_lines lines of max_w pixels
inline std::vector<std::string> wrap(Display &it, BaseFont *f, const std::string &s, int max_w, int max_lines) {
  std::vector<std::string> lines;
  std::string cur, word;
  std::vector<std::string> words;
  for (char c : s) {
    if (c == ' ') {
      if (!word.empty()) words.push_back(word);
      word.clear();
    } else {
      word += c;
    }
  }
  if (!word.empty()) words.push_back(word);
  size_t i = 0;
  for (; i < words.size(); i++) {
    const std::string next = cur.empty() ? words[i] : cur + " " + words[i];
    if (cur.empty() || text_w(it, f, next) <= max_w) {
      cur = next;
      continue;
    }
    lines.push_back(cur);
    cur = words[i];
    if (static_cast<int>(lines.size()) == max_lines) break;
  }
  if (static_cast<int>(lines.size()) < max_lines) {
    if (!cur.empty()) lines.push_back(cur);
    i = words.size();
  }
  if (lines.empty()) return lines;
  std::string &last = lines.back();
  if (i < words.size()) {
    for (; i < words.size(); i++) last += " " + words[i];
    last = ellipsize(it, f, last + "    ", max_w);
  }
  for (auto &l : lines) l = ellipsize(it, f, l, max_w);
  return lines;
}

inline void text(Display &it, int x, int y, BaseFont *f, Color fg, Color bg, TextAlign a, const std::string &s) {
  if (f != nullptr && !s.empty()) it.print(x, y, f, fg, a, s.c_str(), bg);
}

inline void icon_at(Display &it, int x, int y, BaseFont *f, const char *glyph, Color fg, Color bg,
                    TextAlign a = TextAlign::CENTER) {
  if (f != nullptr && glyph != nullptr) it.print(x, y, f, fg, a, glyph, bg);
}

inline void badge(Display &it, const Fonts &f, int cx, int cy, int r, Color c, const char *glyph, Color fg) {
  disc(it, cx, cy, r, c);
  icon_at(it, cx, cy, r >= 30 ? f.icon_l : f.icon_m, glyph, fg, c);
}

inline void sparkle(Display &it, int cx, int cy, int s, Color c) {
  it.filled_triangle(cx - s, cy, cx, cy - s * 2, cx + s, cy, c);
  it.filled_triangle(cx - s, cy, cx, cy + s * 2, cx + s, cy, c);
  it.filled_triangle(cx, cy - s, cx - s * 2, cy, cx, cy + s, c);
  it.filled_triangle(cx, cy - s, cx + s * 2, cy, cx, cy + s, c);
}

// Status bar (y 0..32): icons and battery on the right, optional text on the left
inline void status_bar(Display &it, const Theme &th, const Fonts &f, const Status &s, Color ink, Color bg,
                       const std::string &left = "") {
  int x = 232;
  if (s.battery >= 0) {
    const int bw = 26, bh = 14, by = 9;
    x -= 3;
    rect(it, x, by + 4, 3, 6, ink);
    x -= bw;
    rrect(it, x, by, bw, bh, 4, ink);
    rrect(it, x + 2, by + 2, bw - 4, bh - 4, 3, bg);
    const Color fc = s.charging ? th.good : (s.battery <= 10 ? th.bad : ink);
    const int fw = std::max(2, (bw - 6) * std::min(100, s.battery) / 100);
    rect(it, x + 3, by + 3, fw, bh - 6, fc);
    char pct[16];
    snprintf(pct, sizeof(pct), "%d%%", s.battery);
    x -= 5;
    text(it, x, 16, f.small, s.charging ? th.good : ink, bg, TextAlign::CENTER_RIGHT, pct);
    x -= text_w(it, f.small, pct) + 8;
  }
  static const char *const WIFI[5] = {icon::wifi_off, icon::wifi_1, icon::wifi_2, icon::wifi_3, icon::wifi_4};
  icon_at(it, x, 16, f.icon_s, WIFI[std::max(0, std::min(4, s.wifi_bars))], s.wifi_bars ? ink : mix(ink, bg, 0.55f), bg,
          TextAlign::CENTER_RIGHT);
  x -= 24;
  if (s.bt_on) {
    icon_at(it, x, 16, f.icon_s, s.bt_conn ? icon::bluetooth_connect : icon::bluetooth,
            s.bt_conn ? th.accent2 : mix(ink, bg, 0.4f), bg, TextAlign::CENTER_RIGHT);
    x -= 22;
  }
  if (s.headphones) {
    icon_at(it, x, 16, f.icon_s, icon::headphones, ink, bg, TextAlign::CENTER_RIGHT);
    x -= 22;
  }
  if (!left.empty()) text(it, 10, 16, f.body, ink, bg, TextAlign::CENTER_LEFT, ellipsize(it, f.body, left, x - 16));
}

// ---- Screens --------------------------------------------------------------------

inline void draw_analog(Display &it, const Theme &th, const Clock &c, int cx, int cy, int r) {
  const Color face = th.id == BLOCKS ? th.accent : th.surface;
  const Color hand = th.id == BLOCKS ? th.on_accent : th.ink;
  const Color tick = th.id == BLOCKS ? mix(th.on_accent, th.accent, 0.45f) : th.muted;
  const Color sec = th.id == BLOCKS ? th.bad : th.accent;
  if (th.id == BUBBLE) disc(it, cx, cy + 4, r, th.surface2);
  disc(it, cx, cy, r, face);
  for (int i = 0; i < 12; i++) {
    const float a = i * 0.5236f;
    const int rr = r - 12;
    disc(it, cx + lroundf(rr * sinf(a)), cy - lroundf(rr * cosf(a)), i % 3 == 0 ? 4 : 2, tick);
  }
  auto hand_to = [&](float a, int len, int w, Color col) {
    thick_line(it, cx, cy, cx + lroundf(len * sinf(a)), cy - lroundf(len * cosf(a)), w, col);
  };
  hand_to(((c.hour % 12) + c.minute / 60.0f) * 0.5236f, r * 48 / 100, 9, hand);
  hand_to((c.minute + c.second / 60.0f) * 0.10472f, r * 72 / 100, 6, hand);
  hand_to(c.second * 0.10472f, r * 78 / 100, 2, sec);
  disc(it, cx, cy, 7, sec);
}

inline void draw_home(Display &it, const Theme &th, const Fonts &f, const Status &st, const Clock &c,
                      const HomeInfo &hi, int clock_style) {
  const std::string hm = c.valid ? c.hm() : std::string("--:--");
  const std::string full_date = c.day.empty() ? c.date : c.day + ", " + c.date;

  if (clock_style == 1 && c.valid) {
    it.fill(th.bg);
    status_bar(it, th, f, st, th.status_ink, th.bg, th.id == BLOCKS ? "" : c.day);
    draw_analog(it, th, c, 120, 136, 96);
    return;
  }
  if (clock_style == 2 || !c.valid) {
    it.fill(th.bg);
    status_bar(it, th, f, st, th.status_ink, th.bg);
    text(it, 120, 122, c.valid ? f.large : f.title, th.muted, th.bg, TextAlign::CENTER, hm);
    if (c.valid) text(it, 120, 156, f.small, mix(th.muted, th.bg, 0.35f), th.bg, TextAlign::CENTER, full_date);
    return;
  }

  switch (th.id) {
    case NIGHT: {
      it.fill(th.bg);
      disc(it, 60, 330, 140, th.surface2);
      disc(it, 222, 340, 130, th.surface2);
      disc(it, 200, 58, 32, th.surface2);
      disc(it, 200, 58, 19, hex(0xFFE6A8));
      disc(it, 209, 51, 17, th.surface2);
      static const int STARS[7][3] = {{140, 46, 1}, {98, 40, 1}, {232, 104, 1}, {224, 150, 2}, {200, 172, 1},
                                      {154, 24, 1}, {8, 170, 1}};
      for (const auto &s : STARS) disc(it, s[0], s[1], s[2], s[2] > 1 ? th.ink : th.muted);
      status_bar(it, th, f, st, th.status_ink, th.bg);
      text(it, 16, 54, f.body, th.accent2, th.bg, TextAlign::CENTER_LEFT, c.greeting());
      text(it, 12, 130, f.clock, th.ink, th.bg, TextAlign::BASELINE_LEFT, hm);
      text(it, 18 + text_w(it, f.clock, hm), 130, f.body, th.muted, th.bg, TextAlign::BASELINE_LEFT, c.ampm());
      text(it, 16, 154, f.body, th.muted, th.bg, TextAlign::CENTER_LEFT, full_date);
      auto chip = [&](int x, const char *glyph, Color ic, const std::string &a, const std::string &b) {
        rrect(it, x, 182, 104, 46, 16, th.surface);
        icon_at(it, x + 20, 205, f.icon_s, glyph, ic, th.surface);
        text(it, x + 36, 197, f.body, th.ink, th.surface, TextAlign::CENTER_LEFT, a);
        text(it, x + 36, 216, f.small, th.muted, th.surface, TextAlign::CENTER_LEFT, b);
      };
      if (hi.sleep_left_s) {
        chip(12, icon::timer, th.accent, std::to_string((hi.sleep_left_s + 59) / 60) + " min", "sleep timer");
      } else {
        chip(12, icon::moon, th.accent, hi.bedtime, "bedtime");
      }
      chip(124, icon::sun, th.accent2, hi.wake_on ? hi.wake : std::string("Off"), "wake up");
      return;
    }

    case BLOCKS: {
      it.fill(th.bg);
      rrect(it, 0, -30, 240, 196, 28, th.accent);
      disc(it, 218, 20, 58, hex(0xFFB020));
      disc(it, 218, 20, 30, hex(0xFFE08A));
      status_bar(it, th, f, st, th.on_accent, th.accent, c.day);
      text(it, 12, 122, f.clock, th.on_accent, th.accent, TextAlign::BASELINE_LEFT, hm);
      text(it, 18 + text_w(it, f.clock, hm), 122, f.body, th.on_accent, th.accent, TextAlign::BASELINE_LEFT, c.ampm());
      text(it, 16, 146, f.body, th.on_accent, th.accent, TextAlign::CENTER_LEFT, c.date);
      auto tile = [&](int x, Color col, const char *glyph, const std::string &label) {
        rrect(it, x, 176, 68, 56, 18, col);
        icon_at(it, x + 34, 194, f.icon_s, glyph, th.on_accent, col);
        text(it, x + 34, 218, f.small, th.on_accent, col, TextAlign::CENTER, label);
      };
      char pct[16];
      snprintf(pct, sizeof(pct), "%d%%", std::max(0, st.battery));
      tile(10, th.good, st.charging ? icon::battery_charging : icon::battery, st.battery >= 0 ? pct : "--");
      tile(86, th.accent2, st.wifi_bars ? icon::wifi_4 : icon::wifi_off, st.wifi_bars ? "Online" : "Offline");
      if (hi.sleep_left_s)
        tile(162, th.bad, icon::timer, std::to_string((hi.sleep_left_s + 59) / 60) + " min");
      else
        tile(162, th.bad, icon::moon, hi.bedtime);
      return;
    }

    default: {  // Bubble
      it.fill(th.bg);
      disc(it, 226, 190, 54, th.surface2);
      disc(it, 6, 74, 30, th.surface2);
      status_bar(it, th, f, st, th.status_ink, th.bg);
      const std::string g = c.greeting() + "!";
      const bool day = c.hour >= 6 && c.hour < 18;
      const int gw = text_w(it, f.small, g) + 40;
      rrect(it, 120 - gw / 2, 40, gw, 26, 13, th.surface);
      icon_at(it, 120 - gw / 2 + 16, 53, f.icon_s, day ? icon::sun : icon::moon, day ? th.warn : th.strong[4], th.surface);
      text(it, 120 - gw / 2 + 30, 53, f.small, th.ink, th.surface, TextAlign::CENTER_LEFT, g);
      text(it, 120, 112, f.clock, th.ink, th.bg, TextAlign::CENTER, hm);
      text(it, 120, 156, f.body, th.muted, th.bg, TextAlign::CENTER, full_date);
      rrect(it, 14, 180, 212, 48, 20, th.surface);
      disc(it, 40, 204, 16, th.soft[0]);
      std::string hint = "Pop in a card!";
      const char *glyph = icon::card;
      if (hi.sleep_left_s) {
        hint = "Sleep timer: " + std::to_string((hi.sleep_left_s + 59) / 60) + " min";
        glyph = icon::timer;
      }
      icon_at(it, 40, 204, f.icon_s, glyph, th.accent, th.soft[0]);
      text(it, 64, 204, f.body, th.ink, th.surface, TextAlign::CENTER_LEFT, ellipsize(it, f.body, hint, 154));
      return;
    }
  }
}

inline Color source_colour(const Theme &th, const std::string &source) {
  if (source == "Radio") return th.strong[3];
  if (source == "Bluetooth") return th.accent2;
  if (source == "Music Assistant") return th.strong[4];
  if (source == "Sleep sounds") return th.strong[4];
  if (source == "Storage") return th.strong[0];
  return th.accent;
}

inline void draw_playing(Display &it, const Theme &th, const Fonts &f, const Status &st, const Clock &c,
                         const NowPlaying &np) {
  const std::string now = c.valid ? c.hm() + " " + c.ampm() : "";
  BaseImage *art = np.art;
  const int aw = art ? std::min(120, art->get_width()) : 120, ah = art ? std::min(120, art->get_height()) : 120;
  const std::string sub = np.paused ? std::string("Paused") : np.sub;
  uint32_t hash = 7;
  for (char ch : np.title) hash = hash * 31 + static_cast<uint8_t>(ch);
  const int tint = static_cast<int>(hash % 6);

  switch (th.id) {
    case NIGHT: {
      it.fill(th.bg);
      const int cy = 98;
      disc(it, 120, cy, 68, th.surface2);
      if (art) {
        it.image(120 - aw / 2, cy - ah / 2, art);
        mask_circle(it, 120, cy, 53, 120 - aw / 2, cy - ah / 2, aw, ah, th.surface2);
        mask_circle(it, 120, cy, 68, 120 - aw / 2, cy - ah / 2, aw, ah, th.bg);
      } else {
        disc(it, 120, cy, 53, th.surface);
        icon_at(it, 120, cy, f.icon_l, icon::music, th.strong[tint], th.surface);
      }
      arc(it, 120, cy, 61, 8, 0, 360, th.dim);
      if (np.tracks > 1) arc(it, 120, cy, 61, 8, 0, 360.0f * np.track / np.tracks, th.accent);
      if (np.paused) badge(it, f, 164, 140, 16, th.accent2, icon::pause, th.on_accent);
      status_bar(it, th, f, st, th.status_ink, th.bg, np.source);
      auto lines = wrap(it, f.title, np.title, 220, 2);
      int y = lines.size() > 1 ? 180 : 186;
      for (auto &l : lines) {
        text(it, 120, y, f.title, th.ink, th.bg, TextAlign::CENTER, l);
        y += 22;
      }
      text(it, 120, y + 2, f.body, np.paused ? th.accent2 : th.muted, th.bg, TextAlign::CENTER,
           ellipsize(it, f.body, sub, 220));
      return;
    }

    case BLOCKS: {
      it.fill(th.bg);
      const Color band = source_colour(th, np.source);
      disc(it, 26, 70, 20, th.strong[3]);
      disc(it, 218, 116, 34, th.strong[0]);
      disc(it, 206, 50, 3, th.ink);
      disc(it, 36, 124, 3, th.ink);
      disc(it, 188, 140, 2, th.ink);
      if (art) {
        it.image(120 - aw / 2, 30, art);
        mask_corners(it, 120 - aw / 2, 30, aw, ah, 18, th.bg);
      } else {
        rrect(it, 60, 30, 120, 120, 22, th.surface);
        icon_at(it, 120, 90, f.icon_l, icon::music, th.strong[tint], th.surface);
      }
      if (np.paused) badge(it, f, 172, 44, 16, th.ink, icon::pause, th.on_accent);
      status_bar(it, th, f, st, th.status_ink, th.bg);
      if (!np.source.empty()) {
        const std::string src = ellipsize(it, f.small, np.source, 84);
        const int pw = text_w(it, f.small, src) + 20;
        rrect(it, 8, 6, pw, 20, 10, band);
        text(it, 8 + pw / 2, 16, f.small, th.on_accent, band, TextAlign::CENTER, src);
      }
      rrect(it, 0, 144, 240, 120, 24, band);
      const Color ink = th.on_accent, soft = mix(th.on_accent, band, 0.3f);
      const bool bar = np.tracks > 1;
      auto lines = wrap(it, f.title, np.title, 212, bar ? 1 : 2);
      int y = bar ? 168 : (lines.size() > 1 ? 166 : 176);
      for (auto &l : lines) {
        text(it, 14, y, f.title, ink, band, TextAlign::CENTER_LEFT, l);
        y += 24;
      }
      text(it, 14, y + 2, f.body, soft, band, TextAlign::CENTER_LEFT, ellipsize(it, f.body, sub, 212));
      if (bar) {
        const int bx = 14, bw = 212, byy = 218;
        rrect(it, bx, byy, bw, 9, 4, mix(th.on_accent, band, 0.55f));
        const int fw = std::max(9, bw * np.track / np.tracks);
        rrect(it, bx, byy, fw, 9, 4, th.ink);
        disc(it, bx + fw - 5, byy + 4, 8, th.ink);
        disc(it, bx + fw - 5, byy + 4, 4, band);
      }
      return;
    }

    default: {  // Bubble
      it.fill(th.bg);
      disc(it, 230, 56, 40, th.surface2);
      disc(it, 8, 150, 30, th.surface2);
      status_bar(it, th, f, st, th.status_ink, th.bg, now);
      rrect(it, 62, 40, 120, 120, 24, th.surface2);
      if (art) {
        it.image(120 - aw / 2, 36, art);
        mask_corners(it, 120 - aw / 2, 36, aw, ah, 22, th.bg);
      } else {
        rrect(it, 60, 36, 120, 120, 24, th.soft[tint]);
        icon_at(it, 120, 96, f.icon_l, icon::music, th.strong[tint], th.soft[tint]);
      }
      if (np.paused) badge(it, f, 174, 142, 17, th.accent, icon::pause, th.on_accent);
      auto lines = wrap(it, f.title, np.title, 222, 2);
      int y = lines.size() > 1 ? 174 : 180;
      for (auto &l : lines) {
        text(it, 120, y, f.title, th.ink, th.bg, TextAlign::CENTER, l);
        y += 22;
      }
      text(it, 120, y + 2, f.body, np.paused ? th.accent : th.muted, th.bg, TextAlign::CENTER,
           ellipsize(it, f.body, sub, 222));
      return;
    }
  }
}

// Volume: pct 0..100, or a headphone boost level above 100; scale_max is the top of the gauge
inline void draw_volume(Display &it, const Theme &th, const Fonts &f, const Status &st, int pct, int scale_max,
                        int limit) {
  it.fill(th.bg);
  status_bar(it, th, f, st, th.status_ink, th.bg);
  const int cx = 120, cy = 132, r = 80, w = 16;
  const float A0 = -150.0f, SPAN = 300.0f;
  scale_max = std::max(100, scale_max);
  disc(it, cx, cy, 100, th.id == BUBBLE ? th.surface : th.surface2);
  arc(it, cx, cy, r, w, A0, A0 + SPAN, th.id == BUBBLE ? th.dim : th.dim);
  const Color val = th.id == BLOCKS ? th.accent : (th.id == NIGHT ? th.accent : th.accent2);
  const int base = std::min(pct, 100);
  if (base > 0) arc(it, cx, cy, r, w, A0, A0 + SPAN * base / scale_max, val);
  if (pct > 100) arc(it, cx, cy, r, w, A0 + SPAN * 100 / scale_max, A0 + SPAN * pct / scale_max, th.warn);
  const Color disc_c = th.id == BUBBLE ? th.surface : th.surface2;
  if (limit > 0 && limit < 100) {
    const float a = (A0 + SPAN * limit / scale_max) * 3.14159265f / 180.0f;
    const int lx = cx + lroundf(r * sinf(a)), ly = cy - lroundf(r * cosf(a));
    disc(it, lx, ly, 10, disc_c);
    disc(it, lx, ly, 6, th.id == BLOCKS ? th.bad : (th.id == NIGHT ? th.accent2 : th.accent));
  }
  char num[16];
  snprintf(num, sizeof(num), "%d", pct);
  text(it, cx, cy - 4, f.large, pct > 100 ? th.warn : th.ink, disc_c, TextAlign::CENTER, num);
  text(it, cx, cy + 30, f.small, pct > 100 ? th.warn : th.muted, disc_c, TextAlign::CENTER,
       pct > 100 ? "Boost" : "Volume");
  if (limit > 0 && limit < 100) {
    char lim[16];
    snprintf(lim, sizeof(lim), "Max %d%%", limit);
    const int lw = text_w(it, f.small, lim) + 18;
    const Color pill = th.id == BUBBLE ? th.soft[0] : th.surface;
    rrect(it, cx - lw / 2, 204, lw, 22, 11, pill);
    text(it, cx, 215, f.small, th.id == BUBBLE ? th.accent : th.ink, pill, TextAlign::CENTER, lim);
  }
}

// Card scanned (ok) or not recognised
inline void draw_card(Display &it, const Theme &th, const Fonts &f, const Status &st, bool ok,
                      const std::string &message) {
  Color bg = th.bg, ink = th.ink, badge_c = ok ? th.good : th.bad, badge_fg = th.on_accent;
  if (th.id == BLOCKS) {
    bg = ok ? th.good : th.bad;
    ink = th.on_accent;
    badge_c = Color(255, 255, 255);
    badge_fg = bg;
  }
  if (th.id == BUBBLE) badge_fg = Color(255, 255, 255);
  it.fill(bg);
  if (th.id == NIGHT) {
    disc(it, 120, 96, 80, th.surface2);
    sparkle(it, 44, 52, 5, hex(0xFFE6A8));
    sparkle(it, 200, 44, 4, th.accent);
    sparkle(it, 206, 146, 4, th.good);
    disc(it, 30, 140, 2, th.ink);
    disc(it, 84, 36, 1, th.ink);
  } else if (th.id == BUBBLE) {
    static const int DOTS[8][3] = {{40, 60, 6}, {198, 52, 5}, {60, 140, 4}, {186, 136, 7},
                                   {22, 104, 3}, {214, 98, 4}, {92, 40, 3}, {150, 38, 4}};
    for (int i = 0; i < 8; i++) disc(it, DOTS[i][0], DOTS[i][1], DOTS[i][2], th.strong[i % 6]);
  } else {
    disc(it, 30, 60, 26, mix(bg, Color(255, 255, 255), 0.25f));
    disc(it, 222, 222, 26, mix(bg, th.on_accent, 0.15f));
  }
  status_bar(it, th, f, st, th.id == BLOCKS ? th.on_accent : th.status_ink, bg);
  if (th.id == NIGHT) disc(it, 120, 96, 44, mix(badge_c, th.surface2, 0.6f));
  badge(it, f, 120, 96, 36, badge_c, ok ? icon::check : icon::close, badge_fg);
  const std::string msg = message.empty() ? std::string(ok ? "Card scanned" : "Unknown card") : message;
  auto lines = wrap(it, f.title, msg, 220, 2);
  int y = lines.size() > 1 ? 166 : 172;
  const Color text_bg = th.id == NIGHT ? th.bg : bg;
  for (auto &l : lines) {
    text(it, 120, y, f.title, ink, text_bg, TextAlign::CENTER, l);
    y += 26;
  }
  if (ok && message.empty()) return;
  text(it, 120, y + 2, f.small, th.id == BLOCKS ? mix(ink, bg, 0.3f) : th.muted, text_bg, TextAlign::CENTER,
       ok ? "Here we go!" : "Try another card");
}

// Bluetooth screens: connected / pairing
inline void draw_bluetooth(Display &it, const Theme &th, const Fonts &f, const Status &st, const std::string &title,
                           const std::string &sub, const std::string &sub2) {
  it.fill(th.bg);
  status_bar(it, th, f, st, th.status_ink, th.bg);
  const Color ring = th.id == BUBBLE ? th.soft[2] : th.surface;
  disc(it, 120, 90, 52, ring);
  badge(it, f, 120, 90, 36, th.accent2, icon::bluetooth, th.id == BUBBLE ? Color(255, 255, 255) : th.on_accent);
  text(it, 120, 162, f.title, th.ink, th.bg, TextAlign::CENTER, ellipsize(it, f.title, title, 224));
  text(it, 120, 190, f.body, th.muted, th.bg, TextAlign::CENTER, ellipsize(it, f.body, sub, 224));
  text(it, 120, 214, f.small, th.muted, th.bg, TextAlign::CENTER, sub2);
}

// Toothbrush timer: 5 zones (ends at 30, 60, 90, 120 and 135 s)
inline void draw_toothbrush(Display &it, const Theme &th, const Fonts &f, const Status &st, bool done,
                            uint32_t elapsed_ms, int zone) {
  it.fill(th.bg);
  status_bar(it, th, f, st, th.status_ink, th.bg);
  if (done) {
    if (th.id == BUBBLE) {
      static const int DOTS[6][3] = {{44, 62, 6}, {196, 56, 5}, {62, 144, 4}, {184, 140, 7}, {24, 106, 3}, {216, 100, 4}};
      for (int i = 0; i < 6; i++) disc(it, DOTS[i][0], DOTS[i][1], DOTS[i][2], th.strong[i]);
    } else {
      sparkle(it, 48, 58, 5, th.accent);
      sparkle(it, 194, 52, 4, th.accent2);
      sparkle(it, 200, 140, 4, th.good);
    }
    badge(it, f, 120, 98, 40, th.good, icon::check, th.id == BUBBLE ? Color(255, 255, 255) : th.on_accent);
    text(it, 120, 172, f.title, th.ink, th.bg, TextAlign::CENTER, "Great job!");
    text(it, 120, 200, f.body, th.muted, th.bg, TextAlign::CENTER, "Sparkly clean teeth");
    return;
  }
  static const uint32_t ENDS[5] = {30000, 60000, 90000, 120000, 135000};
  static const char *const ZONES[5] = {"Top left", "Top right", "Bottom left", "Bottom right", "Tongue"};
  zone = std::max(0, std::min(4, zone));
  const int cx = 120, cy = 136, r = 86, w = 18;
  const Color disc_c = th.id == BUBBLE ? th.surface : th.surface2;
  disc(it, cx, cy, r - w / 2 - 4, disc_c);
  const float total = 135000.0f, gap = 7.0f;
  for (int i = 0; i < 5; i++) {
    const float s = (i == 0 ? 0.0f : ENDS[i - 1]) * 360.0f / total + gap / 2;
    const float e = ENDS[i] * 360.0f / total - gap / 2;
    const Color seg = th.strong[i % 6];
    if (i < zone) {
      arc(it, cx, cy, r, w, s, e, seg);
    } else {
      arc(it, cx, cy, r, w, s, e, th.dim);
      if (i == zone) {
        const uint32_t z0 = i == 0 ? 0 : ENDS[i - 1];
        const float p = std::min(1.0f, std::max(0.0f, float(elapsed_ms - std::min(elapsed_ms, z0)) / float(ENDS[i] - z0)));
        if (p > 0.0f) arc(it, cx, cy, r, w, s, s + (e - s) * p, seg);
      }
    }
  }
  const uint32_t left = elapsed_ms >= 135000 ? 0 : (135000 - elapsed_ms + 999) / 1000;
  char t[16];
  snprintf(t, sizeof(t), "%u:%02u", unsigned(left / 60), unsigned(left % 60));
  icon_at(it, cx, cy - 40, f.icon_m, icon::tooth, th.strong[zone % 6], disc_c);
  text(it, cx, cy + 2, f.large, th.ink, disc_c, TextAlign::CENTER, t);
  text(it, cx, cy + 36, f.body, th.id == BLOCKS ? th.strong[zone % 6] : th.muted, disc_c, TextAlign::CENTER, ZONES[zone]);
}

// Wake clock: time to sleep (moon) or good morning (sun)
inline void draw_wake(Display &it, const Theme &th, const Fonts &f, const Status &st, bool morning, const Clock &c) {
  const std::string when = c.hm() + " " + c.ampm();
  if (!morning) {
    const Color SKY = th.id == NIGHT ? th.bg : hex(0x0A0C30), MOON = hex(0xFADE82), STAR = hex(0xBEC3FF);
    it.fill(SKY);
    status_bar(it, th, f, st, hex(0xB9B3FF), SKY);
    disc(it, 120, 100, 44, MOON);
    disc(it, 141, 86, 40, SKY);
    static const int STARS[6][2] = {{52, 62}, {186, 60}, {70, 140}, {176, 132}, {42, 102}, {200, 100}};
    for (const auto &p : STARS) disc(it, p[0], p[1], 2, STAR);
    sparkle(it, 168, 44, 3, MOON);
    text(it, 120, 174, f.title, hex(0xEBEBFF), SKY, TextAlign::CENTER, "Time to sleep");
    text(it, 120, 204, f.body, hex(0x969BD2), SKY, TextAlign::CENTER, when);
  } else {
    const Color DAY = hex(0xFFDB6E), SUN = hex(0xFF8C14), INK = hex(0x3C2300);
    it.fill(DAY);
    status_bar(it, th, f, st, INK, DAY);
    for (int k = 0; k < 12; k++) {
      const float a = k * 0.5236f;
      thick_line(it, 120 + lroundf(44 * cosf(a)), 96 + lroundf(44 * sinf(a)), 120 + lroundf(58 * cosf(a)),
                 96 + lroundf(58 * sinf(a)), 5, SUN);
    }
    disc(it, 120, 96, 34, SUN);
    text(it, 120, 174, f.title, INK, DAY, TextAlign::CENTER, "Good morning!");
    text(it, 120, 204, f.body, INK, DAY, TextAlign::CENTER, when);
  }
}

inline void draw_splash(Display &it, const Theme &th, const Fonts &f, const std::string &name, int dots) {
  it.fill(th.bg);
  if (th.id == BUBBLE) {
    disc(it, 214, 40, 44, th.surface2);
    disc(it, 24, 206, 36, th.surface2);
  }
  const Color c = th.id == BLOCKS ? th.accent : (th.id == NIGHT ? th.accent : th.accent);
  disc(it, 120, 100, 54, c);
  const Color tri = th.id == BUBBLE ? Color(255, 255, 255) : th.on_accent;
  it.filled_triangle(104, 74, 104, 126, 148, 100, tri);
  text(it, 120, 180, f.title, th.ink, th.bg, TextAlign::CENTER, name);
  for (int d = 0; d < 3; d++) disc(it, 106 + d * 14, 214, 4, d < dots ? th.ink : th.dim);
}

}  // namespace yoto_ui
