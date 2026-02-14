#pragma once
#include <vector>
#include <cstdint>
#include <string>

class Serializer {
public:

    // Integer
    static std::vector<uint8_t> serializeUint32(uint32_t value);
    static uint32_t deserializeUint32(const std::vector<uint8_t>& data);

    // String
    static std::vector<uint8_t> serializeString(const std::string& str);
    static std::string deserializeString(const std::vector<uint8_t>& data);

    // Byte Vector
    static std::vector<uint8_t> serializeBytes(const std::vector<uint8_t>& data);
    static std::vector<uint8_t> deserializeBytes(const std::vector<uint8_t>& data);
};
