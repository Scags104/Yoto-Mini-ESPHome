import hashlib

import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import i2c, switch
from esphome.const import CONF_ID
from esphome.core import CORE, HexInt

DEPENDENCIES = ["i2c"]

CONF_RESET_SWITCH = "reset_switch"
CONF_FIRMWARE = "firmware"
CONF_DSP_CONFIG = "dsp_config"
CONF_FIRMWARE_DATA_ID = "firmware_data_id"
CONF_DSP_CONFIG_DATA_ID = "dsp_config_data_id"

# Exact sizes of the stock Yoto rev #04 containers (Open Yoto)
FIRMWARE_SIZE = 0x7F4
DSP_CONFIG_SIZE = 0x39C

# By default the two stock amp files are downloaded at build time from the
# Open Yoto repository, pinned to one commit and checked against known hashes,
# so they are never part of this project. Either option also takes a local
# path (relative to your YAML) or another URL.
OPEN_YOTO_BASE = (
    "https://raw.githubusercontent.com/tensorfish/open-yoto/"
    "26e1417c42a87f6efb3ef6bf44bf6a61e4dd11bc/firmware/components/aw88194/"
)
DEFAULT_FIRMWARE = OPEN_YOTO_BASE + "factory_aw88194_fw.bin"
DEFAULT_DSP_CONFIG = OPEN_YOTO_BASE + "factory_aw88194_cfg_rev04.bin"
KNOWN_SHA256 = {
    DEFAULT_FIRMWARE: "da5b6e7653656ad01a5a3935e803c2612b20cb36168024802ef389f97c1b0b2a",
    DEFAULT_DSP_CONFIG: "994a2ede50f62586c44599cf9300656e34d169d72ebf9736533b8648c7962ca8",
}

HELP = (
    "The AW88194 amp needs the two stock Yoto files factory_aw88194_fw.bin "
    "(2036 bytes) and factory_aw88194_cfg_rev04.bin (924 bytes). By default "
    "they are downloaded from Open Yoto (github.com/tensorfish/open-yoto, "
    "firmware/components/aw88194/). If that isn't possible, download them "
    "yourself and set 'firmware:' and 'dsp_config:' to their local paths. "
    "See 'Amp files' in the README."
)

yoto_aw88194_ns = cg.esphome_ns.namespace("yoto_aw88194")
AW88194Component = yoto_aw88194_ns.class_(
    "AW88194Component", cg.Component, i2c.I2CDevice
)


def _is_url(value):
    return value.startswith("http://") or value.startswith("https://")


def _blob_source(value):
    value = cv.string_strict(value)
    if _is_url(value):
        return cv.url(value)
    if not CORE.relative_config_path(value).is_file():
        raise cv.Invalid(f"Amp file '{value}' not found. {HELP}")
    return value


def _load_blob(source, expected_size, what):
    if _is_url(source):
        from esphome import external_files

        path = external_files.compute_local_file_path("yoto_aw88194", source)
        try:
            data = external_files.download_content(source, path)
        except cv.Invalid as e:
            raise cv.Invalid(f"Couldn't download the amp {what}: {e}. {HELP}") from e
        want = KNOWN_SHA256.get(source)
        if want is not None and hashlib.sha256(data).hexdigest() != want:
            path.unlink(missing_ok=True)
            raise cv.Invalid(
                f"The downloaded amp {what} from {source} doesn't match the known "
                f"stock file. {HELP}"
            )
    else:
        data = CORE.relative_config_path(source).read_bytes()
    if len(data) != expected_size:
        raise cv.Invalid(
            f"Amp {what} '{source}' is {len(data)} bytes; expected {expected_size} "
            f"(0x{expected_size:X}) for the Yoto rev #04 AW88194. {HELP}"
        )
    return data


def _check_blobs(config):
    # Fetch and check now, so a problem shows up when the config is validated
    # rather than halfway through a build (downloads are cached)
    _load_blob(config[CONF_FIRMWARE], FIRMWARE_SIZE, "firmware")
    _load_blob(config[CONF_DSP_CONFIG], DSP_CONFIG_SIZE, "DSP config")
    return config


CONFIG_SCHEMA = cv.All(
    cv.Schema(
        {
            cv.GenerateID(): cv.declare_id(AW88194Component),
            cv.Required(CONF_RESET_SWITCH): cv.use_id(switch.Switch),
            cv.Optional(CONF_FIRMWARE, default=DEFAULT_FIRMWARE): _blob_source,
            cv.Optional(CONF_DSP_CONFIG, default=DEFAULT_DSP_CONFIG): _blob_source,
            cv.GenerateID(CONF_FIRMWARE_DATA_ID): cv.declare_id(cg.uint8),
            cv.GenerateID(CONF_DSP_CONFIG_DATA_ID): cv.declare_id(cg.uint8),
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
    .extend(i2c.i2c_device_schema(0x34)),
    _check_blobs,
)


async def to_code(config):
    var = cg.new_Pvariable(config[CONF_ID])
    await cg.register_component(var, config)
    await i2c.register_i2c_device(var, config)

    sw = await cg.get_variable(config[CONF_RESET_SWITCH])
    cg.add(var.set_reset_switch(sw))

    fw = _load_blob(config[CONF_FIRMWARE], FIRMWARE_SIZE, "firmware")
    fw_arr = cg.progmem_array(
        config[CONF_FIRMWARE_DATA_ID], [HexInt(x) for x in fw]
    )
    cg.add(var.set_firmware(fw_arr, len(fw)))

    cfg = _load_blob(config[CONF_DSP_CONFIG], DSP_CONFIG_SIZE, "DSP config")
    cfg_arr = cg.progmem_array(
        config[CONF_DSP_CONFIG_DATA_ID], [HexInt(x) for x in cfg]
    )
    cg.add(var.set_dsp_config(cfg_arr, len(cfg)))
