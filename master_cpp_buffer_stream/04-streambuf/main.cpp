#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <streambuf>
#include <string>

bool copyBlocks(std::istream& input, std::ostream& output) {
  char block[4]{};
  for (;;) {
    input.read(block, sizeof block);
    const auto count = input.gcount();
    std::cout << "gcount = " << count << '\n';
    // 遇到末尾时，最后一次短读仍可能带回有效字节。
    if (count > 0) {
      output.write(block, count);
    }
    if (!output || input.bad()) {
      return false;
    }
    if (input.eof()) {
      return true;
    }
    if (input.fail()) {
      return false;
    }
  }
}

class RecordingBuffer : public std::streambuf {
public:
  explicit RecordingBuffer(std::streamsize limit) : remaining_(limit) {}
  std::string bytes;
  int syncCalls = 0;

protected:

  std::streamsize xsputn(const char* data, std::streamsize count) override {
    const auto accepted = std::min(count, remaining_);
    bytes.append(data, static_cast<std::size_t>(accepted));
    remaining_ -= accepted;
    std::cout << "xsputn requested=" << count << " accepted=" << accepted << '\n';
    return accepted;
  }

  int sync() override {
    ++syncCalls;
    std::cout << "sync\n";
    return 0;
  }

private:
  std::streamsize remaining_;
};

int main() {
  const std::string record{'\x34', '\x12', '\x03', '\x00', '\x41', '\x00', '\x42'};
  RecordingBuffer full(7);
  std::ostream out(&full);
  out.write(record.data(), record.size());
  if (!out || full.bytes != record || full.syncCalls != 0) return 1;
  out.flush();
  if (!out || full.syncCalls != 1) return 1;

  for (int limit : {5, 4}) {
    RecordingBuffer limited(limit);
    std::ostream destination(&limited);
    std::istringstream source(record);
    const bool copied = copyBlocks(source, destination);
    std::cout << std::boolalpha << "copied=" << copied << " bad=" << destination.bad() << " prefix=";
    for (unsigned char value : limited.bytes) {
      std::cout << ' ' << std::hex << std::uppercase << std::setfill('0')
                << std::setw(2) << static_cast<unsigned>(value);
    }
    std::cout << '\n';
    if (copied || !destination.bad() || limited.bytes != record.substr(0, limit)) return 1;
  }
  return 0;
}
