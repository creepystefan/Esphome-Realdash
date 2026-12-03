#pragma once

#include <vector>
#include "esphome/core/component.h"
#include "esphome/components/uart/uart.h"
#include "esphome/core/defines.h"
#include "esp_rom_crc.h"

#ifdef USE_SENSOR
#include "esphome/components/sensor/sensor.h"
#endif

#ifdef USE_BINARY_SENSOR
#include "esphome/components/binary_sensor/binary_sensor.h"
#endif

#ifdef USE_TEXT_SENSOR
#include "esphome/components/text_sensor/text_sensor.h"
#endif

#ifdef USE_NUMBER
#include "esphome/components/number/number.h"
#endif

#ifdef USE_LOGGER
#include "esphome/components/logger/logger.h"
#endif


namespace esphome::realdash {

constexpr std::array<uint8_t, 3> frame66header = {0x66, 0x33, 0x22};
constexpr std::array<uint8_t, 4> frame44header = {0x44, 0x33, 0x22, 0x11};
constexpr std::array<uint8_t, 5> can_speed_header = {0x67, 0x33, 0x22, 0x02, 0x15};
constexpr std::array<uint8_t, 4> can_mode_header = {0x67, 0x33, 0x22, 0x01};
constexpr std::array<uint8_t, 4> frame_text_header = {0x55, 0x33, 0x22, 0x11};



// Für std::array Header
template <size_t N>
inline void append_bytes(uint8_t *buffer, size_t &pos, const std::array<uint8_t, N> &header) {
  std::memcpy(&buffer[pos], header.data(), N);
  pos += N;
}

// Optional: Überladung für beliebige Einzelwerte (uint8_t, uint32_t, etc.)
template <typename T>
inline void append_bytes(uint8_t *buffer, size_t &pos, const T &value) {
  std::memcpy(&buffer[pos], &value, sizeof(T));
  pos += sizeof(T);
}

inline void append_bytes(uint8_t *buffer, size_t &pos, const uint8_t *payload, size_t len) {
  if (payload != nullptr && len > 0) {
    std::memcpy(&buffer[pos], payload, len);
    pos += len;
  }
}

inline void append_byte_crc(uint8_t *buffer, size_t &pos) {
  uint32_t crc_result = esp_rom_crc32_le(0, buffer, pos);
  append_bytes(buffer, pos, crc_result);
}

inline void log_frame(const char *tag, const uint8_t *data, size_t len) {
  char buf[250 * 3];  
  ESP_LOGD(tag, ">>> %s", format_hex_pretty_to(buf, sizeof(buf), data, len, ':'));
}

inline void parse_can_config(const char *tag, const uint8_t *data, size_t len) {
  if (len >= 15 &&
      std::memcmp(data, can_speed_header.data(), can_speed_header.size()) == 0 &&
      std::memcmp(&data[10], can_mode_header.data(), can_mode_header.size()) == 0) {
    uint8_t can_speed_byte = data[5];
    uint8_t can_mode_byte = data[14];
    ESP_LOGD(tag, "CAN Mode: 0x%02X , CAN Speed: 0x%02X", can_mode_byte, can_speed_byte);
  }
}
/*
inline void log_frame(const char *tag, const uint8_t *data, size_t len) {

     std::string res1;
     char buf1[5];
     for (size_t i = 0; i < len; i++) {
     sprintf(buf1, "%02X", data[i]);
     res1 += buf1;
     res1 += ":";
     }
     ESP_LOGD(tag, ">>> %s", res1.c_str());
}
*/
} // esphome::realdash

