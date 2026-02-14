#include "serialization/Serializer.h"
#include <stdexcept>

std::vector<uint8_t> Serializer::serializeUint32(uint32_t value) {
    return {
        static_cast<uint8_t>((value >> 24) & 0xFF),
        static_cast<uint8_t>((value >> 16) & 0xFF),
        static_cast<uint8_t>((value >> 8) & 0xFF),
        static_cast<uint8_t>(value & 0xFF)
    };
}

uint32_t Serializer::deserializeUint32(const std::vector<uint8_t>& data) {
    if (data.size() != 4)
        throw std::runtime_error("Invalid uint32 data size");

    return (data[0] << 24) |
           (data[1] << 16) |
           (data[2] << 8)  |
           data[3];
}

std::vector<uint8_t> Serializer::serializeString(const std::string& str) {
    std::vector<uint8_t> out = serializeUint32(str.size());
    out.insert(out.end(), str.begin(), str.end());
    return out;
}

std::string Serializer::deserializeString(const std::vector<uint8_t>& data) {
    if (data.size() < 4)
        throw std::runtime_error("Invalid string data");

    uint32_t len = deserializeUint32({data.begin(), data.begin()+4});

    if (data.size() != len + 4)
        throw std::runtime_error("Length mismatch");

    return std::string(data.begin()+4, data.end());
}

std::vector<uint8_t> Serializer::serializeBytes(const std::vector<uint8_t>& data) {
    std::vector<uint8_t> out = serializeUint32(data.size());
    out.insert(out.end(), data.begin(), data.end());
    return out;
}

std::vector<uint8_t> Serializer::deserializeBytes(const std::vector<uint8_t>& data) {
    if (data.size() < 4)
        throw std::runtime_error("Invalid byte data");

    uint32_t len = deserializeUint32({data.begin(), data.begin()+4});

    if (data.size() != len + 4)
        throw std::runtime_error("Length mismatch");

    return std::vector<uint8_t>(data.begin()+4, data.end());
}
