#include <cstddef>
#include <iomanip>
#include <iostream>
#include <optional>
#include <span>
#include <vector>
// span<const std::byte> 视图 借用一段连续范围，通过它只能读取元素
using ByteView = std::span<const std::byte>;

//Cursor 游标，在视图上记录下一次从哪里开始读
class Cursor {
public:
    explicit Cursor(ByteView input) : input_(input) {}

    std::size_t position() const { return position_; }

    std::optional<ByteView> take(std::size_t count)
    {
        if (count > input_.size() - position_) {
            return std::nullopt;
        }
        auto field = input_.subspan(position_, count);
        position_ += count;
        return field;
    }

private:
    ByteView input_;
    std::size_t position_ = 0;
};

void show_take(Cursor& cursor, std::size_t count)
{
    const auto start = cursor.position();
    const auto field = cursor.take(count);
    std::cout << "take(" << count << ")  " << start << " -> " << cursor.position();
    if (!field) {
        std::cout << "  insufficient bytes\n";
        return;
    }
    std::cout << "  ok, size=" << field->size();
    for (std::byte value : *field) {
        std::cout << ' ' << std::uppercase << std::hex << std::setfill('0')
                  << std::setw(2) << std::to_integer<unsigned>(value) << std::dec;
    }
    std::cout << '\n';
}

int main()
{
    // vector<std::byte> 持有者 拥有并管理存储
    const std::vector<std::byte> record{
        std::byte{0x34}, std::byte{0x12}, std::byte{0x03}, std::byte{0x00},
        std::byte{0x41}, std::byte{0x00}, std::byte{0x42}
    };
    Cursor cursor{record};
    show_take(cursor, 4);  // 0x34 0x12 0x03 0x00
    show_take(cursor, 3);  // 0x41 0x00 0x42
    show_take(cursor, 0); //
    show_take(cursor, 1); //  insufficient bytes
}
