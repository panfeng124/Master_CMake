# 第 5 课 · 编写 BinaryWriter

> obtains characters to insert from successive locations of an array

`ostream::write(s, n)` 从 `s` 开始依次取字符，写满 `n` 个或遇到输出失败时停止。因此载荷中间的零也会被写出。[C++ 标准草案](https://eel.is/c++draft/ostream.unformatted#5)

## 先手算一条记录

| 偏移 | 字段 | 输入 | 预期字节 |
| --- | --- | --- | --- |
| 0、1 | 编号 | 0x1234 | 34 12 |
| 2、3 | 载荷长度 | 3 | 03 00 |
| 4、5、6 | 载荷 | A、零字节、B | 41 00 42 |

`writeRecord` 依次写编号、载荷长度和载荷。前两个字段都调用 `writeU16LE`，用掩码取低八位，再右移八位取高字节。按这个顺序填数组，主机采用哪种字节序都能生成同一格式。载荷已经排好序，直接交给 `writeBytes`。构造载荷视图时显式给长度 3，使视图覆盖中间的零和末尾的 B。

`BinaryWriter` 借用调用者的输出流。示例由 `checkRecord` 持有字符串流，在写完后取出字节并与手算样本比较。要写文件，可将以二进制模式打开的 `std::ofstream` 传给同一构造函数。

## 复现

在本课目录打开 PowerShell，运行

```powershell
g++ -std=c++17 -Wall -Wextra main.cpp -o "$env:TEMP\lesson05-writer.exe"
& "$env:TEMP\lesson05-writer.exe"
```

第一行应为 `34 12 03 00 41 00 42`，第二行把编号换为 `0x3412`，应为 `12 34 03 00 41 00 42`。第三行省略视图长度，得到 `34 12 01 00 41`。第四行显式取两个字节，得到 `34 12 02 00 41 00`。四行均显示 PASS，退出码为 0。
