#pragma once

#include "esphome/core/component.h"
#include "esphome/components/sensor/sensor.h"
#include "../realdash.h"

namespace esphome::realdash {

class RealdashSensor : public sensor::Sensor, public Component, public RealdashDevice {
 public:
  void set_canid(uint32_t canid) { this->canid_ = canid; }
  void set_offset(uint8_t offset) { this->offset_ = offset; }

  void on_frame44(uint32_t canid, const uint8_t *payload) override;
  void dump_config() override;

 protected:
  uint32_t canid_{0};
  uint8_t offset_{0};
};

}  // namespace esphome::realdash
