#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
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

bool copyStringAll(std::istringstream& input, std::ostringstream& output) {
  auto* buffer = input.rdbuf();
  // sgetc() 只查看下一个字符。此写法遇到空输入会直接返回 false。
  if (buffer->sgetc() == std::char_traits<char>::eof()) {
    return false;
  }
  output << buffer;
  return static_cast<bool>(output);
}

int main() {
  const std::string record{'\x34', '\x12', '\x03', '\x00', '\x41', '\x00', '\x42'};
  std::istringstream input(record);
  std::ostringstream output;
  std::cout << "memory copy\n";
  if (!copyBlocks(input, output) || output.str() != record) {
    return 1;
  }

  const std::string result = output.str();
  std::cout << "copied = " << result.size() << "\nbytes =";
  for (unsigned char byte : result) {
    std::cout << ' ' << std::uppercase << std::hex << std::setfill('0')
              << std::setw(2) << static_cast<unsigned>(byte);
  }
  std::cout << std::dec << '\n';

  std::istringstream wholeInput(record);
  std::ostringstream wholeOutput;
  if (!copyStringAll(wholeInput, wholeOutput) || wholeOutput.str() != record) {
    return 1;
  }

  std::ifstream source("source.txt", std::ios::binary);
  if (!source) {
    std::cerr << "Cannot open source.txt\n";
    return 1;
  }
  std::ofstream target("target.txt", std::ios::binary);
  std::cout << "file copy\n";
  if (!target || !copyBlocks(source, target)) {
    std::cerr << "Cannot copy to target.txt\n";
    return 1;
  }
  target.close();
  return target ? 0 : 1;
}
