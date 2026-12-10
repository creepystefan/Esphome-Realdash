#include "realdash_sensor.h"
#include "esphome/core/log.h"
#include <cstring>

namespace esphome::realdash {

static const char *TAG = "realdash.sensor";

void RealdashSensor::on_frame44(uint32_t canid, const uint8_t *payload) {
  if (canid != this->canid_) {
    return;
  }

  float value = 0.0f;
  std::memcpy(&value, &payload[this->offset_], sizeof(float));
  this->publish_state(value);
}

void RealdashSensor::dump_config() {
  LOG_SENSOR("", "Realdash Sensor", this);
  ESP_LOGCONFIG(TAG, "  CAN-ID: 0x%08" PRIx32, this->canid_);
  ESP_LOGCONFIG(TAG, "  Position: %s", this->offset_ == 0 ? "id1" : "id2");
}

}  // namespace esphome::realdash
