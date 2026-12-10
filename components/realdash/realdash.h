#pragma once
#include "helpdefines.h"

namespace esphome::realdash {
 
 class RealdashDevice;

class Realdash : public uart::UARTDevice, public Component {
 public:
 
 Realdash() = default;

#ifdef USE_SENSOR
  std::vector<esphome::sensor::Sensor *> sensors;
  void register_sensor(uint32_t canid, uint8_t len, uint8_t size, std::vector<esphome::sensor::Sensor *> sensors);
#endif

#ifdef USE_BINARY_SENSOR
  void register_binary_sensor(uint32_t canid, esphome::binary_sensor::BinarySensor *binary_sensor);
#endif

#ifdef USE_TEXT_SENSOR
  void register_text_sensor(uint32_t canid, esphome::text_sensor::TextSensor *text_sensor);
#endif

#ifdef USE_NUMBER
  std::vector<esphome::number::Number *> numbers;
  void register_number(uint32_t canid, uint8_t len, uint8_t size, std::vector<esphome::number::Number *> numbers);
#endif


float get_setup_priority() const override;
void register_device(RealdashDevice *device) { this->devices_.push_back(device); }
void setup() override;
void loop() override;
void dump_config() override;
void send44(uint32_t canid_, uint32_t data1, uint32_t data2 );
//void send66(uint32_t canid_, uint8_t size_identifier, const uint8_t *payload, size_t payload_len);
void send66(uint32_t canid_, uint8_t size_identifier, const uint8_t *payload, size_t payload_len);
void send_text(uint32_t canid_);


private:

  uint32_t canid_;

  using sensor_type_t = enum { TYPE_SENSOR, TYPE_BINARY_SENSOR, TYPE_TEXT_SENSOR, TYPE_NUMBER };
  using sensors_t = struct {
    uint8_t size;
    uint32_t canid;
    uint8_t len;
    sensor_type_t type;
    
  #ifdef USE_SENSOR
    std::vector<esphome::sensor::Sensor *> sensors;
  #endif

  #ifdef USE_BINARY_SENSOR
      esphome::binary_sensor::BinarySensor *binary_sensor;
  #endif

  #ifdef USE_TEXT_SENSOR
      esphome::text_sensor::TextSensor *text_sensor;
  #endif

  #ifdef USE_NUMBER
    std::vector<esphome::number::Number *> numbers;
  #endif
    
};

  std::vector<sensors_t> sensors_;


  protected:
   std::vector<RealdashDevice *> devices_;
   uint32_t zero = 0x00;
   
     
  

};

class RealdashDevice {
 public:
  void set_parent(Realdash *parent) { parent_ = parent; }
  
  //void send66(uint32_t canid_, uint8_t size_identifier, const uint8_t *payload, size_t payload_len) {
  //  this->parent_->send66(canid_, size_identifier, payload, payload_len); }

  //void send44(uint32_t canid_, uint32_t data1 = 0, uint32_t data2 = 0) {
   // this->parent_->send44(canid_, data1, data2); }

  virtual void on_frame44(uint32_t canid, const uint8_t *payload) {}
  
   

 protected:
  friend Realdash;
  Realdash *parent_;
};

}  // namespace esphome::realdash
