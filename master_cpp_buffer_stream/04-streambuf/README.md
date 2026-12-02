# 第 4 课 · 观察流缓冲区

> the function calls rdbuf()->pubsync()

流处于可输出状态时，显式 flush 请求关联的缓冲区同步。缓冲区用 sync 实现自己的同步行为。[C++ 标准草案](https://eel.is/c++draft/ostream.unformatted)

输入沿用七字节记录 34 12 03 00 41 00 42。先让 ostream 一次写完，再显式同步。RecordingBuffer 的 xsputn 记录请求数与接受数，sync 记录调用次数。本例在内存中保存字节，同步时只记录事件。

第二次使用上一课的 copyBlocks，每次最多读四字节。目的端总共只接受五字节。第二块读到三个，写入一个，ostream 设置 badbit，copyBlocks 返回 false。已经接受的五字节仍留在目的端。

在课时目录打开 PowerShell，运行

```powershell
$env:Path = 'C:\Program Files\JetBrains\CLion 2025.3.2\bin\mingw\bin;' + $env:Path
g++ -std=c++17 -Wall -Wextra main.cpp -o lesson.exe
.\lesson.exe
```

核对一次七字节写入后出现一次 sync，限量复制的前缀为 34 12 03 00 41。再将额度设为 4，第二轮仍读到 3 字节，实际写入 0 字节，最终前缀为 34 12 03 00。退出码 0 表示各组结果都已核对。
