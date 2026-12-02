#include <cstdint>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <string_view>

class BinaryWriter {
public:
    explicit BinaryWriter(std::ostream& output) : output_(output) {}

    void writeBytes(std::string_view bytes) {
        if (!bytes.empty()) {
            output_.write(bytes.data(), static_cast<std::streamsize>(bytes.size()));
        }
    }

    // 小端序要求低八位排在高八位之前。
    void writeU16LE(std::uint16_t value) {
        const unsigned char bytes[] = {
            static_cast<unsigned char>(value & 0xFF),
            static_cast<unsigned char>(value >> 8)
        };
        writeBytes({reinterpret_cast<const char*>(bytes), sizeof bytes});
    }

    void writeRecord(std::uint16_t id, std::string_view payload) {
        if (payload.size() > 4096) {
            throw std::length_error("payload exceeds 4096 bytes");
        }
        writeU16LE(id);
        writeU16LE(static_cast<std::uint16_t>(payload.size()));
        writeBytes(payload);
    }

private:
    std::ostream& output_;
};

bool checkRecord(std::uint16_t id, std::string_view payload, std::string_view expected) {
    std::ostringstream output;
    BinaryWriter writer(output);
    writer.writeRecord(id, payload);
    const std::string actual = output.str();

    std::cout << std::hex << std::uppercase << std::setfill('0')
              << "id=0x" << std::setw(4) << id << "  ";
    for (unsigned char byte : actual) {
        std::cout << std::setw(2) << static_cast<unsigned>(byte) << ' ';
    }
    const bool matches = output.good() && actual == expected;
    std::cout << (matches ? " PASS\n" : " FAIL\n");
    return matches;
}

int main() {
    using namespace std::string_view_literals;
    const bool original = checkRecord(0x1234, std::string_view{"A\0B", 3}, "\x34\x12\x03\x00\x41\x00\x42"sv);
    const bool swapped = checkRecord(0x3412, std::string_view{"A\0B", 3}, "\x12\x34\x03\x00\x41\x00\x42"sv);
    const bool implicitLength = checkRecord(0x1234, std::string_view{"A\0B"}, "\x34\x12\x01\x00\x41"sv);
    const bool twoBytes = checkRecord(0x1234, std::string_view{"A\0B", 2}, "\x34\x12\x02\x00\x41\x00"sv);
    return original && swapped && implicitLength && twoBytes ? 0 : 1;
}
