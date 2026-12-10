import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import sensor
from esphome.const import CONF_OFFSET
from .. import realdash_ns, Realdash, RealdashDevice, CONF_CANID

CONF_REALDASH_ID = "realdash_id"

RealdashSensor = realdash_ns.class_(
    "RealdashSensor", sensor.Sensor, cg.Component, RealdashDevice
)

CONFIG_SCHEMA = (
    sensor.sensor_schema(RealdashSensor)
    .extend(
        {
            cv.GenerateID(CONF_REALDASH_ID): cv.use_id(Realdash),
            cv.Required(CONF_CANID): cv.int_range(min=1, max=0xFFFFFFFF),
            cv.Optional(CONF_OFFSET, default=0): cv.int_range(min=0, max=4),
        }
    )
    .extend(cv.COMPONENT_SCHEMA)
)


async def to_code(config):
    var = await sensor.new_sensor(config)
    await cg.register_component(var, config)

    parent = await cg.get_variable(config[CONF_REALDASH_ID])
    cg.add(var.set_parent(parent))
    cg.add(var.set_canid(config[CONF_CANID]))
    cg.add(var.set_offset(config[CONF_OFFSET]))
    cg.add(parent.register_device(var))
