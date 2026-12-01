import esphome.codegen as cg
import esphome.config_validation as cv
from esphome.components import uart, binary_sensor, sensor, text_sensor, number, switch
from esphome.const import (
    CONF_BINARY_SENSORS,
    CONF_ID,
    CONF_NAME,
    CONF_SENSORS,
    CONF_BINARY_SENSORS,
    CONF_TEXT_SENSORS,
    CONF_SWITCH,
)




CONF_CANID = "canid"
CONF_NUMBERS = "numbers"
# CONF_ID1 to CONF_ID16
for i in range(1, 17):
    globals()[f"CONF_ID{i}"] = f"id{i}"


DEPENDENCIES = ["uart"]
CODEOWNERS = ["@creepystefan"]


realdash_ns = cg.esphome_ns.namespace("realdash")
Realdash = realdash_ns.class_("Realdash", cg.Component, uart.UARTDevice)
RealdashDevice = realdash_ns.class_("RealdashDevice")


def validate_sequential_ids(config):
    for i in range(2, 17):
        current_key = f"id{i}"
        prev_key = f"id{i - 1}"
        if current_key in config and prev_key not in config:
            raise cv.Invalid(
                f"'{current_key}' must not be set when '{prev_key}' is missing."
            )
    return config

CONFIG_SENSORS_SCHEMA = cv.All (
  cv.Schema(
    {
        cv.Required(CONF_CANID): cv.int_range(min=1, max=0xFFFFFFFF),
        cv.Required(CONF_ID1): cv.use_id(sensor.Sensor),
            **{
                cv.Optional(f"id{i}"): cv.use_id(sensor.Sensor)
                for i in range(2, 17)
            },
    }
),
validate_sequential_ids,
)

CONFIG_BINARY_SENSORS_SCHEMA = cv.Schema(
    {
        cv.Required(CONF_ID1): cv.use_id(binary_sensor.BinarySensor),
        cv.Required(CONF_CANID): cv.int_range(min=1, max=0xFFFFFFFF),
    }
)

CONFIG_TEXT_SENSORS_SCHEMA = cv.Schema(
    {
        cv.Required(CONF_ID1): cv.use_id(sensor.Sensor),
        cv.Required(CONF_CANID): cv.int_range(min=1, max=0xFFFFFFFF),
    }
)



CONFIG_NUMBERS_SCHEMA = cv.All (
    cv.Schema(
    {
        cv.Required(CONF_CANID): cv.int_range(min=1, max=0xFFFFFFFF),
        cv.Required(CONF_ID1): cv.use_id(number.Number),
            **{
                cv.Optional(f"id{i}"): cv.use_id(number.Number)
                for i in range(2, 17)
            },
                
    }
),
validate_sequential_ids,
)



CONFIG_SCHEMA = cv.Schema(
    {
        cv.GenerateID(): cv.declare_id(Realdash),
        cv.Optional(CONF_SENSORS): cv.ensure_list(CONFIG_SENSORS_SCHEMA),
        cv.Optional(CONF_BINARY_SENSORS): cv.ensure_list(CONFIG_BINARY_SENSORS_SCHEMA),
        cv.Optional(CONF_TEXT_SENSORS): cv.ensure_list(CONFIG_TEXT_SENSORS_SCHEMA),
        cv.Optional(CONF_NUMBERS): cv.ensure_list(CONFIG_NUMBERS_SCHEMA),
    }
).extend(uart.UART_DEVICE_SCHEMA)




async def to_code(config):
     
   var = cg.new_Pvariable(config[CONF_ID])
   await cg.register_component(var, config)
   await uart.register_uart_device(var, config)
      
   

   for sensor_cfg in config.get(CONF_SENSORS, []):
       sensors = [
           await cg.get_variable(sensor_cfg[f"id{i}"])
           for i in range(1, 17)
           if f"id{i}" in sensor_cfg
       ]
       count = len(sensors)
       anzahl = 17 if count == 1 else count + 15
       size = count * 4
       cg.add(var.register_sensor(sensor_cfg[CONF_CANID], anzahl, size, sensors))
       
       

   for sensor_cfg in config.get(CONF_BINARY_SENSORS, []):
        s = await cg.get_variable(sensor_cfg[CONF_ID1])
        cg.add(var.register_binary_sensor(sensor_cfg[CONF_CANID], s))

   for text_sensor_cfg in config.get(CONF_TEXT_SENSORS, []):
        s = await cg.get_variable(sensor_cfg[CONF_ID1])
        cg.add(var.register_text_sensor(sensor_cfg[CONF_CANID], s))

   
   for number_cfg in config.get(CONF_NUMBERS, []):
       numbers = [
           await cg.get_variable(number_cfg[f"id{i}"])
           for i in range(1, 17)
           if f"id{i}" in number_cfg
       ]
       count = len(numbers)
       anzahl = 17 if count == 1 else count + 15
       size = count * 4
       cg.add(var.register_number(number_cfg[CONF_CANID], anzahl, size, numbers))
       
async def register_realdash_device(var, config):
    parent = await cg.get_variable(config[CONF_REALDASH_ID])
    cg.add(var.set_parent(parent))


 
