# 第 18 课 · 把 C++17 版本依赖收回到库的实现

> Libraries and targets following PRIVATE are linked to, but are not made part of the link interface.
>
> 本机 `cmake --help-command target_link_libraries`。[CMake 官方命令手册](https://cmake.org/cmake/help/latest/command/target_link_libraries.html#libraries-for-a-target-and-or-its-dependents)

*following PRIVATE* 指命令中列在 PRIVATE 后面的依赖。目标自己会使用这些依赖，而 *link interface* 描述它对下游公开的链接要求。本课关心编译效果：lab_status 私有使用纯头文件库 lab_version 后，它仍能获得版本头文件的路径、C++17 要求和 Debug 宏，应用则可以用 C++14 编译。

## 从第 17 课的运行结果出发

应用包含 status.h 时，也会读到内联函数返回的 std::string_view。只改链接作用域会重现上一课找不到 lab/version.h 的错误。要缩小依赖范围，先设计一个 C++14 调用方可以独立读懂的声明，再让 status.cpp 负责取得版本字符串。

## 独立练习（40 分钟）

1. **整理公共接口（10 分钟）。** 打开 app/include/lab/status.h，包含标准头文件 `<string>`，将内联版本函数改成命名空间 lab 内的声明 `std::string status_version();`，移除版本头文件。应用继续输出这个函数返回的字符串。
2. **移入实现（10 分钟）。** 在 app/status.cpp 包含 lab/version.h，定义版本函数。用 `std::string{version()}` 显式构造返回值，让调用方得到自己的字符串。把 main.cpp 中的 Debug 条件移到 print_status() 的函数体里，只在宏生效时调用 print_diagnostics()。main.cpp 在打印版本号后直接调用 print_status()。
3. **收回依赖（5 分钟）。** 在 app/CMakeLists.txt 中，让 lab_status 对 lab_core 的依赖继续使用 PUBLIC，把 lab_version 放入 PRIVATE 列表。更新旁边描述旧头文件的注释。应用仍只链接 lab_status。
4. **按配置验收（15 分钟）。** 在本课目录打开 PowerShell。配置时指定 C++14 基线，以便从实际编译命令看出哪个目标提高了标准。

   ```powershell
   $cm = 'C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe'
   & $cm -S . -B build -G "Visual Studio 18 2026" -DCMAKE_CXX_STANDARD=14
   & $cm --build build --config Debug --target lab_probe --verbose
   .\build\app\Debug\lab_probe.exe
   & $cm --build build --config Release --target lab_probe --verbose
   .\build\app\Release\lab_probe.exe
   ```

   从编译器命令中记录 main.cpp、status.cpp 各自的 `/std:` 参数。验收时应分别看到 C++14、C++17。Debug 应输出 `LAB v4!` 和 `Diagnostics enabled`，Release 应只输出版本行。如果 Debug 缺少第二行，检查哪个源文件还在判断 LAB_DEBUG_DIAGNOSTICS，以及编译该文件的目标能否收到宏。

**英文表达。** 用本课的文件名补全：Only ___ includes the version header now, so ___ can be compiled as C++14.
