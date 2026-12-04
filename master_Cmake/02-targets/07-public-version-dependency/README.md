# 第 17 课 · 让中间库传递公共头文件的 C++17 要求

> Usage requirements of a target's dependencies affect compilation of its own sources.
>
> [CMake 官方文档 · target_link_libraries](https://cmake.org/cmake/help/latest/command/target_link_libraries.html)

一个目标所依赖的库，可以通过自身声明的使用要求影响这个目标源文件的编译。这里的 *usage requirements* 包括头文件搜索路径和最低 C++ 标准。先把原文中的 *a target* 理解成 lab_status，再换成 lab_probe，分别想想编译器会读到哪些头文件。

## 从一行 include 找到依赖

上节课的应用直接使用 lab_version。这次应用只链接 lab_status，并通过它的公共头文件取得版本号。起始代码已经接好这条调用路径：

- 在 app/main.cpp 中，应用包含 lab/status.h，调用 lab::status_version()。
- 在 app/include/lab/status.h 中，内联函数返回 std::string_view，并调用 lab/version.h 中的 version()。
- 在 app/status.cpp 中，库自身也包含 lab/status.h。同一个头文件会分别进入库和应用的编译过程。

打开 app/CMakeLists.txt。lab_version 已经通过 INTERFACE 提供 version/include、cxx_std_17 和 Debug 诊断宏。复做实验时，先将这一行改为 `target_link_libraries(lab_status PUBLIC lab_core PRIVATE lab_version)`，作为对照起点。这样编译 status.cpp 时可以使用这些要求，编译下游 main.cpp 时却缺少它们。公共头文件只要包含另一个库的头文件，读这个公共头文件的使用方也得能找到它。

## 独立实验（40 分钟）

**先预测（5 分钟）。** 在文件里找到 lab_status 与 lab_probe 各自的 target_link_libraries 调用。写下 status.cpp 和 main.cpp 中哪一个会先报错，以及报错所指的头文件名。

**复现（10 分钟）。** 在本课目录打开 PowerShell，用 C++14 作基线，让标准的提升可见。先构建应用，CMake 会同时安排依赖库的构建。

```powershell
$cm = 'C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe'
& $cm -S . -B build -G "Visual Studio 18 2026" -DCMAKE_CXX_STANDARD=14
& $cm --build build --config Debug --target lab_probe --verbose
```

先找到 lab_status.lib 的生成记录，再找第一条 C1083。诊断指向 status.h 里的 include，末尾的 lab_probe.vcxproj 表明当时正在编译应用。检查生成的工程设置，记录修复前三个目标的语言标准。

```powershell
Select-String -Path build/app/lab_core.vcxproj,build/app/lab_status.vcxproj,build/app/lab_probe.vcxproj -Pattern '<LanguageStandard>'
```

**改一处（10 分钟）。** 调整 lab_status 对 lab_version 的链接作用域，让编译库自身和编译下游代码时都能使用版本接口。应用仍然只链接 lab_status。再次执行同一条构建命令，再运行程序。

```powershell
& $cm --build build --config Debug --target lab_probe --verbose
.\build\app\Debug\lab_probe.exe
```

**验收（15 分钟）。** 再查一次 LanguageStandard，找出哪个目标从 stdcpp14 变成 stdcpp17。最终 lab_status、lab_probe 均使用 C++17，lab_core 保持 C++14。Debug 程序应先输出 LAB v4!，再输出 Diagnostics enabled。结合 main.cpp 中的条件编译，说明第二行输出还能证明哪项使用要求到达了应用。用一句英语补全：The version dependency must be public because users of status.h need ___.
