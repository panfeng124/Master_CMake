# 第 15 课：让应用只在 Debug 配置调用诊断函数

> The conditions may be based on the build configuration, target properties, platform information, or any other queryable information.
>
> [CMake 官方手册 · Generator Expressions](https://cmake.org/cmake/help/latest/manual/cmake-generator-expressions.7.html#introduction)

条件可以取决于构建配置、目标属性、平台信息或其他可查询的信息。这里的 *be based on* 是“取决于”，*build configuration* 在本课指 Visual Studio 工程中的 Debug 或 Release。

## 从接口目标到一行输出

上节课的 `lab_probe` 已经链接了 `lab_version`，所以编译 `main.cpp` 时能找到版本头文件。打开本目录的 `app/main.cpp`，你会看到打印版本号后，程序每次都调用 `print_diagnostics()`。本课目标是用同一份源码和同一个构建目录生成两种行为。

接口目标也能给使用方提供编译宏。在 `app/CMakeLists.txt` 中，给已有的 `lab_version` 加一条使用要求：

```cmake
target_compile_definitions(lab_version INTERFACE
    "$<$<CONFIG:Debug>:LAB_DEBUG_DIAGNOSTICS>"
)
```

从内往外读。内层 `$<CONFIG:Debug>` 在 Debug 下得到 1，在 Release 下得到 0。外层 `$<条件:内容>` 在条件为 1 时给出宏名，否则给出空串。CMake 在生成 Visual Studio 工程时为各配置写入相应的编译设置。构建时用 `--config` 选择其中一套。

`INTERFACE` 把这条要求传给使用 `lab_version` 的目标。这里收到宏的是编译 `main.cpp` 的 `lab_probe`。已有的 `LAB_VERBOSE` 由 `lab_core` 私有使用，控制诊断函数体里的输出。本课把新宏用在调用处，就能单独观察应用收到的编译要求。

## 独立练习（40 分钟）

1. **预测（5 分钟）。** 阅读上述英文，用一句英语预测 Release 配置下编译 `main.cpp` 时是否定义新宏。
2. **修改（15 分钟）。** 打开 `app/CMakeLists.txt`，把新要求写在声明 `lab_version` 之后。然后在 `app/main.cpp` 中用 `#ifdef LAB_DEBUG_DIAGNOSTICS` 和 `#endif` 包住诊断调用。想一想版本输出应该放在哪一侧。
3. **构建并运行（10 分钟）。** 在本课目录打开 PowerShell，执行下列命令。本机使用 Visual Studio 自带的 CMake。

   ```powershell
   Set-Alias cmake 'C:\Program Files\Microsoft Visual Studio\18\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe'
   cmake -S . -B build -G "Visual Studio 18 2026"
   cmake --build build --config Debug --target lab_probe --verbose
   .\build\app\Debug\lab_probe.exe
   cmake --build build --config Release --target lab_probe --verbose
   .\build\app\Release\lab_probe.exe
   ```

   两次运行都应输出 `LAB v4!`。Debug 应再输出一行 `Diagnostics enabled`，Release 应在版本行后结束。
4. **验证原因（10 分钟）。** 比较两份日志里编译 `main.cpp` 的命令，查找 `LAB_DEBUG_DIAGNOSTICS`。也可以在 `build/app/lab_probe.vcxproj` 搜索宏名，向上找到对应的 `ItemDefinitionGroup`，核对其配置条件。用自己的话把接口目标、编译命令和两次运行输出连起来。
