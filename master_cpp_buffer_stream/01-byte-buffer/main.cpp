#include <cstddef>
#include <iomanip>
#include <iostream>
#include <string_view>
#include <vector>

using Buffer = std::vector<std::byte>;

void dump(std::string_view label, const Buffer& bytes)
{
    std::cout << label << "  size=" << bytes.size()
              << "  capacity=" << bytes.capacity() << '\n';

    for (std::size_t offset = 0; offset < bytes.size(); ++offset) {
        std::cout << '[' << offset << "] "
                  << std::hex << std::uppercase << std::setfill('0') << std::setw(2)
                  << std::to_integer<unsigned int>(bytes[offset]) << std::dec << '\n';
    }
}

void append(Buffer& target, const Buffer& suffix)
{
    // 逐个取出 suffix 中的字节，追加到 target 末尾。
    for (std::size_t offset = 0; offset < suffix.size(); ++offset) {
        target.push_back(suffix[offset]);
    }
}

int main()
{
    Buffer payload{std::byte{0xFF}, std::byte{0x00}, std::byte{0x42}};
    dump("initial", payload);

    payload.reserve(8);
    dump("after reserve", payload);

    payload.push_back(std::byte{0x7E});
    dump("after append", payload);

    Buffer payload2{std::byte{0x41}, std::byte{0x00}, std::byte{0x42}};
    payload2.reserve(8);

    append(payload2,{});
    dump("after first append", payload2);

    append(payload2,Buffer{std::byte{0x00}});
    dump("after second append", payload2);


    payload2.resize(6, std::byte{0xCC});
    dump("after grow", payload2);

    payload2.resize(2);
    dump("after shrink", payload2);

}
