# 第 1 课 · 用 Buffer 持有并查看字节

> The size of the sequence is not changed.

这是 C++ 标准草案对 `vector::reserve` 的说明。这里的 *size of the sequence* 指已经存在的元素个数。先写下你的预测：对于载荷 `41 00 42`，调用 `reserve(8)` 后，程序会打印几个字节？最后一行的偏移和值是什么？[英文原文，第 6 段](https://eel.is/c++draft/vector.capacity#6)

## 从三字节载荷开始

[main.cpp](main.cpp) 中的 `Buffer` 是 `std::vector<std::byte>` 的别名。变量 `payload` 持有一段连续内存。三个初始化值各放入一个元素，`00` 也占一个完整的位置。第 5 课写日志时，长度字段就取自这段载荷的 `size()`。

顺着 `main()` 中的三次 `dump` 调用读代码。

| 调用时刻 | 看哪一行代码 | 预期看到什么 |
| --- | --- | --- |
| 初始 | `offset < bytes.size()` | 偏移从 0 起，三行依次为 `[0] 41`、`[1] 00`、`[2] 42` |
| 预留后 | `payload.reserve(8)` | 容量至少为 8，长度仍为 3，打印出的三行相同。此时能按下标访问的范围是 0 到 2 |
| 追加后 | `payload.push_back(std::byte{0x7E})` | 长度变为 4，出现 `[3] 7E`。已有容量足够容纳新元素 |

`dump` 通过 `const Buffer&` 查看同一份数据。`std::to_integer<unsigned int>` 取出字节的数值供输出，`std::hex`、`std::setw(2)` 和 `std::setfill('0')` 让零也显示成两位的 `00`。每行末尾的 `std::dec` 让下一个偏移和长度继续用十进制显示。

## 编译并核对预测

在本机 PowerShell 中运行以下命令。第一行进入课时目录，第二行让当前终端找到 CLion 附带的编译器及其运行库。`g++` 使用 C++17 编译并链接 `main.cpp`，最后一行运行生成的程序。

```powershell
Set-Location 'F:\PF\LAB\Master_CMake\master_cpp_buffer_stream\01-byte-buffer'
$env:Path = 'C:\Program Files\JetBrains\CLion 2025.3.2\bin\mingw\bin;' + $env:Path
g++ -std=c++17 -Wall -Wextra -Wpedantic main.cpp -o byte-buffer.exe
.\byte-buffer.exe
```

将三段输出与上表对照。不同实现可以预留更多空间，因此按 `capacity() >= 8` 核对预留结果。每次改完源码后，重新执行最后两行。

## 独立练习 · 构造带尾零的载荷

保留课堂示例，在 `main()` 末尾从一份新的 `41 00 42` 开始。先在纸上写下各步的有效长度，再逐步实现，每步调用一次 `dump`。

1. 为新载荷预留至少 8 个位置。自己写一个追加函数，接收目标缓冲区的引用和一段独立的后缀缓冲区。先追加空后缀，再用同一个函数追加单字节后缀 `00`。核对两次有效长度分别为 3 和 4，第二次输出完整的 `41 00 42 00`。
2. 对这四个字节调用 `resize(6, std::byte{0xCC})`。预测哪些位置会填入 `CC`，再与输出逐字节核对。随后调用 `resize(2)`，检查还有哪些偏移可以访问。
3. 留下预留后、追加后、两次调整长度后的输出。假设此时要把载荷写入日志，分别说明每一步的长度字段应填多少，以及为什么 `capacity()` 不能给出这个值。

完成标志是能用自己的程序重现中间与末尾两个 `00`，并从输出解释 `reserve`、`push_back` 和 `resize` 分别何时改变有效长度。
