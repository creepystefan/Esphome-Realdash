#include "esphome/core/log.h"
#include "realdash.h"
#include "esphome/components/uart/uart.h"
#include <stdio.h>
#include "esp_rom_crc.h"

namespace esphome::realdash {

static const char *TAG = "Realdash";
static constexpr uint16_t MAX_FRAME_SIZE = 256;

void Realdash::setup() {
}


#ifdef USE_NUMBER

  void Realdash::register_number(uint32_t canid, uint8_t len, uint8_t size, std::vector<esphome::number::Number *> numbers) {
    sensors_t s;
    s.size = size;
    s.canid = canid;
    s.len = len;
    s.numbers = numbers;
    s.type = TYPE_NUMBER;
      this->sensors_.push_back(s);

  }

#endif

#ifdef USE_SENSOR

  void Realdash::register_sensor(uint32_t canid, uint8_t len, uint8_t size, std::vector<esphome::sensor::Sensor *> sensors) {
    sensors_t s;
    s.size = size;
    s.canid = canid;
    s.len = len;
    s.sensors = sensors;
    s.type = TYPE_SENSOR;
      this->sensors_.push_back(s);

  }

#endif


#ifdef USE_BINARY_SENSOR
void Realdash::register_binary_sensor(uint32_t canid, esphome::binary_sensor::BinarySensor *binary_sensor) {
  sensors_t s;
  s.canid = canid;
  s.binary_sensor1 = binary_sensor1;
  s.binary_sensor2 = binary_sensor2;
  s.binary_sensor3 = binary_sensor3;
  s.binary_sensor4 = binary_sensor4;
  s.binary_sensor5 = binary_sensor5;
  s.binary_sensor6 = binary_sensor6;
  s.binary_sensor7 = binary_sensor7;
  s.binary_sensor8 = binary_sensor8;
  s.binary_sensor9 = binary_sensor9;
  s.binary_sensor10 = binary_sensor10;
  s.binary_sensor11 = binary_sensor11;
  s.binary_sensor12 = binary_sensor12;
  s.binary_sensor13 = binary_sensor13;
  s.binary_sensor14 = binary_sensor14;
  s.binary_sensor15 = binary_sensor15;
  s.binary_sensor16 = binary_sensor16;
  s.type = TYPE_BINARY_SENSOR;
  
  this->sensors_.push_back(s);
  }
#endif


void Realdash::loop() {
 if (this->available() > 0) {
    uint8_t data[MAX_FRAME_SIZE];
    size_t len = 0;

    // Bytes direkt in das statische Array lesen (bis MAX_FRAME_SIZE erreicht ist)
    while (this->available() > 0 && len < MAX_FRAME_SIZE) {
      if (this->read_byte(&data[len])) {
        len++;
      }
    }
    log_frame(TAG, data, len);
    parse_can_config(TAG, data, len);

    // Eingehende Frame 44 Pakete parsen (4B Header + 4B CAN-ID + 8B Payload = 16 Bytes)
    for (size_t i = 0; i + 16 <= len; i++) {
      if (std::memcmp(&data[i], frame44header.data(), frame44header.size()) == 0) {
        uint32_t incoming_canid;
        std::memcpy(&incoming_canid, &data[i + 4], sizeof(uint32_t));
        const uint8_t *payload = &data[i + 8];

        for (auto *device : this->devices_) {
          device->on_frame44(incoming_canid, payload);
        }
        i += 15; // Springt zum Ende dieses 16-Byte-Frames
      }
    }
  }
  

  for (sensors_t s : this->sensors_) {
    
    switch (s.type) {
#ifdef USE_SENSOR
      case TYPE_SENSOR: {
        if (s.sensors.empty() || s.sensors[0] == nullptr || !s.sensors[0]->has_state()) {
        continue;
        }
         
         uint8_t buffer[64] = {0}; // Platz für 2x 4 Bytes
        
        for (size_t i = 0; i < s.sensors.size(); i++) {
          if (s.sensors[i] != nullptr && s.sensors[i]->has_state()) {
            memcpy(&buffer[i * 4], &s.sensors[i]->state, sizeof(uint32_t));
          }
        }
          
        uint8_t send_size = (s.size == 4) ? 8 : s.size;
        send66(s.canid, s.len, buffer, send_size);
        break;
      }
      
#endif

#ifdef USE_NUMBER
      case TYPE_NUMBER: {
        if (s.numbers.empty() || s.numbers[0] == nullptr || !s.numbers[0]->has_state()) {
          continue;
        }

        uint8_t buffer[64] = {0};

        for (size_t i = 0; i < s.numbers.size(); i++) {
          if (s.numbers[i] != nullptr && s.numbers[i]->has_state()) {
            memcpy(&buffer[i * 4], &s.numbers[i]->state, sizeof(uint32_t));
          }
        }

        uint8_t send_size = (s.size == 4) ? 8 : s.size;
        send66(s.canid, s.len, buffer, send_size);
        break;
      }
#endif

#ifdef USE_BINARY_SENSOR
      case TYPE_BINARY_SENSOR:
        
        if (!s.binary_sensor->has_state()) {
          continue;
        }
        if (s.binary_sensor2 != nullptr) {
          if (s.binary_sensor1->state && s.binary_sensor2->state) {
            data[1] = 0x11;
          }
          if (!s.binary_sensor1->state && s.binary_sensor2->state) {
            data[1] = ox01;
          }
          if (s.binary_sensor1->state && !s.binary_sensor2->state) {
            data[1] = ox10;
          }
        }
        if (s.binary_sensor->state) {
           data1[1] = 0x10;
        }
       

          first4 = ((uint32_t)data[1] << 24) | 
                   ((uint32_t)zero8 << 16) | 
                   ((uint32_t)zero8 << 8)  | 
                   (uint32_t)zero8;
          second4 = ((uint32_t)zero8 << 24) | 
                    ((uint32_t)zero8 << 16) | 
                    ((uint32_t)zero8 << 8)  | 
                    (uint32_t)zero8;
                 
        send44(s.canid, first4, second4);

        break;
#endif
      default:
        
        continue;
    }
  }
} 


void Realdash::send66(uint32_t canid_, uint8_t size_identifier, const uint8_t *payload, size_t payload_len) {
  uint8_t data[MAX_FRAME_SIZE];
  size_t pos = 0;
  append_bytes(data, pos, frame66header);    
  append_bytes(data, pos, size_identifier); 
  append_bytes(data, pos, canid_); 
  append_bytes(data, pos, payload, payload_len);  
  append_byte_crc(data, pos);
     //log_frame(TAG, data, pos);
  this->write_array(data, pos);
  this->flush();
  
}

void Realdash::send44(uint32_t canid_, uint32_t data1, uint32_t data2) {   
  //uint8_t frame44header[4] = {0x44, 0x33, 0x22, 0x11};
  uint8_t data[MAX_FRAME_SIZE];
  size_t pos = 0;
  append_bytes(data, pos, frame44header);    
  append_bytes(data, pos, canid_);
  append_bytes(data, pos, data1);
  append_bytes(data, pos, data2);
    //og_frame(TAG, data, pos);
  this->write_array(data, pos);
  this->flush();
 }


void Realdash::send_text(uint32_t canid_) {
  
  uint8_t data[MAX_FRAME_SIZE];
  size_t pos = 0;
  append_bytes(data, pos, frame_text_header);
  append_bytes(data, pos, canid_);
  log_frame(TAG, data, pos);
  this->write_array(data, pos);
  this->write_str("Hello this is a test");
  this->flush();
 }


void Realdash::dump_config(){
    ESP_LOGCONFIG(TAG, "Realdash Component");

      ESP_LOGCONFIG(TAG, "  Realdash-Data:");
  for (sensors_t s : this->sensors_) {
    ESP_LOGCONFIG(TAG, "  - CAN-ID: 0x%08" PRIx32 "\n", s.canid);
    
     }
   }
float Realdash::get_setup_priority() const { return esphome::setup_priority::AFTER_WIFI; }

}  // namespace esphome::realdash
