# 第 3 课 · 分块复制字节流

输入为上一课的记录 `34 12 03 00 41 00 42`。打开 [main.cpp](main.cpp)，先预测两次请求 4 字节各能取到多少，再从仓库根目录运行示例。

~~~powershell
cd .\master_cpp_buffer_stream\03-stream-copy
g++ -std=c++20 -Wall -Wextra -Wpedantic main.cpp -o stream-copy.exe
.\stream-copy.exe
~~~

标准草案用 “The number of characters extracted by the last unformatted input member function called for the object” 定义 `gcount()` 的返回值。这里使用 `char` 流，每个字符占一个字节。每次 `read` 后取得的计数，就是本轮可以交给 `write` 的字节数。[C++ 标准草案 · 无格式输入](https://eel.is/c++draft/istream.unformatted#3)

第一次读取覆盖缓冲区的四格。第二次只更新前三格，第四格仍保留上轮的内容。短读遇到输入末尾时，`read` 会设置 `eofbit` 和 `failbit`，已经取得的三个字节仍然有效。示例先写出这三个字节，再结束循环。末尾追加 `7E` 时，前两次读取都正好装满四格，第三次读得零字节才发现末尾。

## 课上讨论

**字符串流与文件流为什么能共用复制循环？** `copyBlocks` 的形参是 `std::istream&` 和 `std::ostream&`。读取、计数和写入都通过公共接口完成，所以 `main` 可以先传入字符串流，再传入以二进制模式打开的文件流。运行后可用 `fc.exe /b source.txt target.txt` 逐字节核对文件。

**什么时候能省掉缓冲数组和循环？** 整段搬运可以写成 `output << input.rdbuf()`，由标准库从当前读取位置复制到末尾。这个重载在一个字符也没写出时会设置输出流的 `failbit`。设计返回值时，需要先确定空输入是否算复制成功。[C++ 标准草案 · 流缓冲区插入](https://eel.is/c++draft/ostream.inserters#9)

同一个 `<<` 遇到整数会选择另一个重载。在本机默认十进制格式下，`out << 42` 写入字符 `4` 和 `2`，对应字节 `34 32`；`out.put('\x2A')` 写入单个字节 `2A`。
