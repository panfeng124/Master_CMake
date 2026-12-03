# 第 16 课：让版本头文件把 C++17 要求传给应用

> Feature requirements are evaluated transitively by consuming the link implementation.
>
> [CMake 官方手册 · Compile Feature Requirements](https://cmake.org/cmake/help/latest/manual/cmake-compile-features.7.html#compile-feature-requirements)

CMake 会沿目标的链接依赖关系，把依赖声明的编译特性要求计算到使用方。这里的 *feature requirements* 是编译代码时要满足的条件；*transitively* 表示这些要求可以沿依赖关系传递。读完先试着用一句英语回答：Which target compiles the version header when building this application?

## 工程问题（5 分钟）

上节课的 lab_version 已经告诉 lab_probe 去哪里找头文件，以及 Debug 下要定义哪个宏。这次要让 lab::version() 返回 C++17 的 std::string_view。lab_version 是纯头文件目标，编译器在编译 main.cpp 时才会读到函数体。如果以后又有一个程序链接 lab_version，它也需要相同的语言模式。

## 先观察缺失的要求（15 分钟）

1. 在本课目录打开 PowerShell。打开 app/version/include/lab/version.h，包含 <string_view>，把 version() 的返回类型改成 std::string_view，继续返回字符串字面量 "v4"。字面量在程序运行期间一直存在，返回的视图可以安全地引用它。
2. 保留 app/main.cpp 和 CMake 脚本不变。用 C++14 建立对照，这样即使换到默认使用较新标准的编译器，也能观察到差异。本机命令如下。

   ```powershell
   $cmake = 'C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe'
   & $cmake -S . -B build -G "Visual Studio 17 2022" -DCMAKE_CXX_STANDARD=14
   & $cmake --build build --config Debug --target lab_probe --verbose
   ```

3. 区分配置与编译。配置应成功，编译 main.cpp 时应出现与 string_view 有关的诊断。记录第一条相关诊断、编译目标和出错的源文件或头文件。

## 把要求放到接口上（10 分钟）

在 app/CMakeLists.txt 中找到 lab_version 的声明，给它增加一条编译特性要求。命令形式是 `target_compile_features(<目标> <作用域> <特性>)`。这里用 `INTERFACE` 向使用方提出要求，用 `cxx_std_17` 表示至少 C++17。已有的 `target_link_libraries(lab_probe PRIVATE lab_status lab_version)` 会让 lab_probe 消费这个接口。保留配置时的 C++14 基线，观察哪些目标的实际编译设置改变了。

## 用构建证据验收（10 分钟）

```powershell
& $cmake --build build --config Debug --target lab_probe --verbose
.\build\app\Debug\lab_probe.exe
Select-String -Path build/app/lab_probe.vcxproj,build/app/lab_core.vcxproj -Pattern '<LanguageStandard>'
```

- 修改后，Debug 程序应依次打印 `LAB v4!` 和 `Diagnostics enabled`。输出延续上节课的行为。
- 在 main.cpp 的编译命令中查找 `/std:c++17`，或在 lab_probe.vcxproj 中找到 `stdcpp17`。对照 lab_core，它没有链接 lab_version，不会从这个接口收到 C++17 要求。
- 用一句话解释为什么 lab_probe 写的是 PRIVATE，却仍会收到 lab_version 的标准要求。再想想，如果使用方本来就在 C++20 模式下，`cxx_std_17` 会要求把它降级吗？
