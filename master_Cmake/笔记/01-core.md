# 核心原理学习笔记

<a id="lesson-01"></a>

## 第 1 课 · 从 main.cpp 到 lab_cli.exe

[本课练习](../01-core/01-first-target/README.md)

### 在 PowerShell 中准备环境

`Set-Location`（简写为 `cd`）切换到练习目录。`$clion` 保存 CLion 工具目录的路径，`$env:Path` 决定当前终端去哪里查找程序。把三个工具目录放在前面，并保留原有的搜索路径。

```powershell
Set-Location (Join-Path (git rev-parse --show-toplevel) 'master_Cmake/01-core/01-first-target')
$clion = 'C:\Program Files\JetBrains\CLion 2025.3.2\bin'
$env:Path = "$clion\cmake\win\x64\bin;$clion\ninja\win\x64;$clion\mingw\bin;$env:Path"
```

我在哪个目录？实际调用的是哪套工具？分别用下面两条命令检查。

```powershell
Get-Location
Get-Command cmake, ninja, g++
```

### 配置项目并生成规则

```powershell
cmake -S . -B build -G Ninja
```

| 参数 | 英文助记 | 在这条命令中的作用 |
| --- | --- | --- |
| `-S .` | Source | 从当前目录读取顶层 `CMakeLists.txt`。 |
| `-B build` | Build | 把构建文件写入当前目录下的 `build` 子目录。目录不存在时，CMake 会创建它。 |
| `-G Ninja` | Generator | 选择 Ninja 生成器，写出 Ninja 能读的构建规则。 |

本次实际练习中的 `build` 和 `build_pf` 已配置为使用 Visual Studio 生成器。要在同一份源码上试上面的 Ninja 示例，把 `-B build` 换为 `-B build_ninja`，后续构建时也使用 `build_ninja`。

### 构建指定目标

```powershell
cmake --build build --target lab_cli
```

| 写法 | 怎么读 |
| --- | --- |
| `--build` | 进入构建模式，让 CMake 调用已配置的构建工具。 |
| `build` | 去哪里构建？填配置时传给 `-B` 的目录。 |
| `--target lab_cli` | 构建哪个目标？名字来自 `add_executable(lab_cli main.cpp)` 的第一个参数。 |

**改完文件后要重新生成规则吗？** 只改 `main.cpp` 的内容，直接构建即可，构建工具会重新编译并链接。如果使用 Ninja 时修改了 `CMakeLists.txt`，下次构建时 Ninja 通常会先调用 CMake 重新生成规则，再继续构建。

### 英文帮助速查

出处：本机 `cmake --help`。读 `Explicitly specify a source directory` 时，*specify* 是“指定”，*source directory* 是“源码目录”。

```text
-S <path-to-source>          = Explicitly specify a source directory.
-B <path-to-build>           = Explicitly specify a build directory.
-C <initial-cache>           = Pre-load a script to populate the cache.
-D <var>[:<type>]=<value>    = Create or update a cmake cache entry.
-U <globbing_expr>           = Remove matching entries from CMake cache.
-G <generator-name>          = Specify a build system generator.
-T <toolset-name>            = Specify toolset name if supported by generator.
-A <platform-name>           = Specify platform name if supported by generator.
```

<a id="lesson-02"></a>

## 第 2 课：只构建一个目标

[本课练习](../01-core/02-build-one-target/README.md)

### 配置 Ninja 构建目录

分别为 Debug 和 Release 配置一个目录。用 `-G Ninja` 选择生成器，用 `-DCMAKE_BUILD_TYPE` 选择配置。

```powershell
cmake -S . -B build-ninja-debug -G Ninja -DCMAKE_BUILD_TYPE=Debug
cmake -S . -B build-ninja-Release -G Ninja -DCMAKE_BUILD_TYPE=Release
```

### 构建目标

构建默认目标，本课的两个程序都包含在内。

```powershell
cmake --build build-ninja-debug
```

用 `--target` 指定想构建的目标，多个名字用空格分隔。下面的命令选中了本课的两个程序，只选第一个时可以去掉 `lab_cli_pf`。

```powershell
cmake --build build-ninja-debug --target lab_cli lab_cli_pf
```

用 `cmake --help` 查看命令行帮助。

### 打卡时的实际输出

本次练习现场使用 Ninja，构建目录为 `build`。分别运行其中的程序：

```text
lab_cli.exe     → LAB v2 new!
lab_cli_pf.exe  → LAB v2!
```

<a id="lesson-03"></a>

## 第 3 课：从日志看懂增量构建

[本课练习](../01-core/03-incremental/README.md)

**构建成功为什么不等于重新编译过？**

源码自上次编译以来没有变化，已有的目标文件仍是最新的，所以构建工具跳过了编译。

The build tool skipped compilation because the source code had not changed since the previous build.

<a id="lesson-04"></a>

## 第 4 课：只移走 exe，观察链接怎样恢复它

[本课练习](../01-core/04-restore-executable/README.md)

### 查询 CMake 命令帮助

```powershell
cmake --help-command-list
cmake --help-command add_custom_command
```

第一条列出 CMake 命令的名称。第二条显示 `add_custom_command` 的用法说明。

### 只移走可执行文件后再构建

保持源码和配置文件不变，只移走目标的 `.exe`，再构建同一个目标。原先编译得到的 `.obj` 目标文件仍是最新的，构建工具就会跳过编译，由链接器用已有的目标文件重新生成 `.exe`。

<a id="lesson-05"></a>

## 第 5 课：移走 main.obj，跟踪重新编译和链接

[本课练习](../01-core/05-restore-object/README.md)

`--verbose` 本身不会强制编译器再运行一次。

我的预测：移走 `main.obj` 后再次构建 `lab_cli`，将重新编译并链接。

<a id="lesson-06"></a>

## 第 6 课：用普通变量给目标命名

[本课练习](../01-core/06-target-variable/README.md)

### STATUS

```cmake
message(STATUS "value of variable app is ${app}")
```

`STATUS` 决定消息怎样显示，行首的 `-- ` 是 CMake 加的。

### 变量和字符串

要看参数写在命令的哪个位置，以及有没有用 `${...}` 取值。在这条消息里，要把变量的值填进字符串，就写 `${app}`。

<a id="lesson-08"></a>

## 第 8 课：用配置选项和缓存控制程序输出

[本课练习](../01-core/08-option-cache/README.md)

`option(<变量名> "<帮助文字>" [初始值])`

| 参数 | 本课的值 | 作用 |
| --- | --- | --- |
| 变量名（必填） | `LAB_VERBOSE` | 给开关起名。脚本里用 `if(LAB_VERBOSE)` 判断，命令行用 `-DLAB_VERBOSE=ON` 开启。 |
| 帮助文字（必填） | `"Print the LAB diagnostic line"` | 描述这个开关控制什么。引号让含空格的整句话作为一个参数传入。 |
| 初始值（可选） | `OFF` | 变量还没有值时，用它初始化。通常写 `ON` 或 `OFF`，省略时默认 `OFF`。 |

### 缓存与重新配置

配置时，CMake 将选项的值保存在构建目录的 `CMakeCache.txt` 中。再次构建或修改脚本后重新配置，已有缓存值通常会保留。生成的构建规则则由当前脚本和选项值共同决定。

可以只清除一项缓存：

```powershell
cmake -S . -B build-a -U LAB_VERBOSE
```

`-U LAB_VERBOSE` 清除指定条目；本课的 `option()` 随后用默认值 `OFF` 重新创建它。

### 配置消息

`message([模式] "消息内容")`

- `STATUS` 显示常规配置进度，例如 `-- LAB_VERBOSE=ON`。命令行默认显示到这一级。
- `WARNING` 向用户发出警告，继续配置。

<a id="lesson-09"></a>

## 第 9 课：让子目录里的 LAB 程序单独开启诊断

[本课练习](../01-core/09-directory-scope/README.md)

### 进入子目录时发生了什么

```cmake
add_subdirectory(app)
```

CMake 执行到这一行时，会进入 `app` 目录，处理完里面的 `CMakeLists.txt`，再回到顶层执行下一条命令。

通过 `add_subdirectory()` 加入的每个子目录都有自己的变量作用域。在 `app` 中用 `set(LAB_VERBOSE "ON")` 设置普通变量后，子目录读到 `ON`。回到父目录后，仍读到缓存中的 `OFF`。

### 给目标定义编译宏

```cmake
if(LAB_VERBOSE)
    target_compile_definitions(lab_probe PRIVATE LAB_VERBOSE)
endif()
```

`if(LAB_VERBOSE)` 读取 CMake 变量并判断真假。条件成立时，下一行给 `lab_probe` 自身的源码定义名为 `LAB_VERBOSE` 的宏，因此 `main.cpp` 里的 `#ifdef LAB_VERBOSE` 成立。这条命令只写了宏名，没有把 CMake 变量的值传给宏。

假设程序 `lab_probe` 链接库 `lab_core`，在库上设置编译宏时，三个关键字的效果如下。

| 给 `lab_core` 用哪个关键字 | 编译 `lab_core` 时有这个宏？ | 编译 `lab_probe` 时也有这个宏？ |
| --- | --- | --- |
| `PRIVATE` | 有 | 无 |
| `PUBLIC` | 有 | 有 |
| `INTERFACE` | 无 | 有 |

<a id="lesson-10"></a>

## 第 10 课：把诊断输出拆到第二个源文件

[本课练习](../01-core/10-multi-source/README.md)

The executable target `lab_probe` is built from the source files `main.cpp` and `diagnostics.cpp`.

```cmake
if (LAB_VERBOSE)
    target_compile_definitions(lab_probe PRIVATE LAB_VERBOSE)
endif ()
```

如果 CMake 变量 `LAB_VERBOSE` 为真，就在编译 `lab_probe` 自身的源文件时定义同名宏。`diagnostics.cpp` 中的 `#ifdef LAB_VERBOSE` 检查这个宏是否已定义，决定要不要编入诊断输出。

### 打卡时助手复现的两条诊断

从本课源码的临时副本中摘录：

```text
main.cpp(7,5): error C3861: “print_diagnostics”: 找不到标识符
main.obj : error LNK2019: 无法解析的外部符号 "void __cdecl print_diagnostics(void)" (?print_diagnostics@@YAXXZ)，函数 main 中引用了该符号
```

第一条出现在编译阶段。在 `main.cpp` 中包含 `diagnostics.h` 后，编译器就能看到函数声明。第二条出现在链接阶段。把 `diagnostics.cpp` 加入 `add_executable()` 的源文件清单后，链接器就能从对应的目标文件中找到函数定义。
