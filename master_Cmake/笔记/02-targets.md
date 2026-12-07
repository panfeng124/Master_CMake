# 目标与依赖传播学习笔记

<a id="lesson-11"></a>

## 第 11 课：把诊断实现拆成静态库

[本课练习](../02-targets/01-static-diagnostics/README.md)

### 声明库目标

~~~cmake
add_library(<name> [<type>] [EXCLUDE_FROM_ALL] <sources>)
~~~

- `<name>` 是必填的库目标名。
- 库类型包括静态库（`STATIC`）和动态库（`SHARED`）。接口库用 `add_library(<name> INTERFACE)` 声明。
- `EXCLUDE_FROM_ALL` 将目标排除在默认构建集合之外。显式构建它或构建依赖它的目标时，仍会构建它。
- `<sources>` 是源文件列表。

### 链接依赖

~~~cmake
target_link_libraries(<target> <PRIVATE|PUBLIC|INTERFACE> <item>...)
~~~

`<target>` 是当前目标。`<item>` 可以是其他 CMake 目标、系统库名、库文件的绝对路径或导入目标（Imported Target）。

链接 CMake 目标时，除了链接库，还要考虑依赖目标的使用要求（usage requirements）。

| 关键字       | 当前目标使用依赖 | 使用者继承该依赖的使用要求 |
|-----------|----------|---------------|
| PRIVATE   | 是        | 否             |
| PUBLIC    | 是        | 是             |
| INTERFACE | 否        | 是             |

本课中，只构建 lab_probe 也会自动构建它需要的 lab_core。给 lab_probe 设置的私有宏不会反向传给 lab_core。检查 LAB_VERBOSE
的代码在 diagnostics.cpp 里，所以要给编译它的 lab_core 设置宏。

### 加入子目录

~~~cmake
add_subdirectory(source_dir [binary_dir] [EXCLUDE_FROM_ALL])
~~~

| 参数               | 是否必填 | 含义                 |
|------------------|------|--------------------|
| source_dir       | 是    | 子目录的源码目录           |
| binary_dir       | 否    | 子目录对应的构建目录         |
| EXCLUDE_FROM_ALL | 否    | 将该子目录排除在父目录的默认构建之外 |

CMake 会：

1. 读取根目录的 CMakeLists.txt。
2. 遇到 add_subdirectory(src)。
3. 进入 src 目录，处理其中的 CMakeLists.txt。
4. 遇到 add_subdirectory(core)，继续处理 core。
5. 遇到 add_subdirectory(renderer)，继续处理 renderer。
6. 完成整个工程的配置。
   最终，所有目录定义的 Target 都进入同一个 CMake 构建系统。

这里有一个重要认识：
add_subdirectory 并不是创建一个独立的 CMake 项目，而是将子目录纳入当前项目的构建体系。

add_subdirectory() 处理子目录时，子目录会继承父目录的普通变量。
子目录中修改普通变量，通常不会反向影响父目录。

核心思想：一个目录负责一个相对独立的模块，每个模块自己定义 Target，模块之间通过 Target 建立依赖。

<a id="lesson-12"></a>

## 第 12 课：让静态库传递头文件搜索路径

[本课练习](../02-targets/02-public-includes/README.md)

```cmake
target_include_directories(
        <target>
        <INTERFACE|PUBLIC|PRIVATE>
        <目录1>
        <目录2>
        ...
)
```

PRIVATE、PUBLIC、INTERFACE 是理解这个命令的核心。

- `PRIVATE`：仅自己使用
- `PUBLIC`：自己和使用者都使用
- `INTERFACE`：只给使用者使用

```cmake
target_include_directories(MyLib
        PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<INSTALL_INTERFACE:include>
)
```

这里使用了 CMake 的生成器表达式：

- BUILD_INTERFACE：项目在本地构建时使用的头文件目录。
- INSTALL_INTERFACE：项目安装后，使用者应该搜索的头文件目录。

这样同一个库既能在开发环境中使用，也能在安装后被其他项目引用。

<a id="lesson-13"></a>

## 第 13 课：用三个目标验证 PUBLIC 与 PRIVATE 链接

[本课练习](../02-targets/03-link-visibility/README.md)

依赖关系是 `lab_probe → lab_status → lab_core`。`add_library()` 声明静态库目标，`target_link_libraries()` 声明它的依赖和传播范围。

### 中间库怎样传递头文件搜索路径

核心库先通过 `PUBLIC` 提供头文件搜索路径。

```cmake
target_include_directories(lab_core PUBLIC include)
target_link_libraries(lab_status PRIVATE lab_core)
target_link_libraries(lab_probe PRIVATE lab_status)
```

- 中间一行用 `PRIVATE` 时，`lab_status` 可以使用 `lab_core` 的头文件搜索路径，`lab_probe` 接收不到这条路径。构建应用时，我遇到了报错 `无法打开包括文件: “lab/diagnostics.h”: No such file or directory`。
- 把中间一行改成 `target_link_libraries(lab_status PUBLIC lab_core)` 后，`lab_status` 会继续向 `lab_probe` 传递这条路径。应用构建成功并能运行。

### 核心库怎样提供头文件搜索路径

如果改为 `target_include_directories(lab_core PRIVATE include)`，这条路径只供 `lab_core` 自己编译时使用。`lab_status` 无论用 `PRIVATE` 还是 `PUBLIC` 链接 `lab_core`，都无法从这条依赖获取该路径，`lab_probe` 也一样。

### 打卡复查

在临时副本里，把核心库的搜索路径改为 `PRIVATE` 后，`status.cpp` 首先报 `C1083`，缺少 `lab/status.h`。本课的两个头文件共用 `app/include`，编译器先读到 `status.h` 的包含指令。

让应用只调用 `print_status()`，并让中间库私有链接核心库时，最终的 `link.exe` 命令里仍有 `lab_status.lib` 和 `lab_core.lib`。应用成功运行。

<a id="lesson-14"></a>

## 第 14 课：用 INTERFACE 目标提供纯头文件版本库

[本课练习](../02-targets/04-interface-library/README.md)

```cmake
add_library(lab_version INTERFACE)
target_include_directories(lab_version INTERFACE version/include)
```

第一行创建接口库目标。本例没有给它指定源文件，版本函数的定义写在头文件里。第二行把头文件搜索目录提供给依赖方，方便应用通过 `#include <lab/version.h>` 引用它。

接口库可以按需要声明使用要求。应用需要头文件搜索路径时，库用 `target_include_directories(... INTERFACE ...)` 提供路径；应用需要编译宏时，库可以单独用 `target_compile_definitions(... INTERFACE ...)` 提供宏。

```cmake
add_compile_definitions(LAB_DEBUG)
```
1. 将 LAB_DEBUG 添加到当前目录的编译定义中。
2. 当前目录中已经创建的 Target 也会被追加该宏。
3. 当前目录后续创建的 Target 会继承该宏。
4. 后续通过 add_subdirectory() 处理的子目录也会继承该宏。

<a id="lesson-15"></a>

## 第 15 课：让应用只在 Debug 配置调用诊断函数

[本课练习](../02-targets/05-debug-interface-definition/README.md)

```cmake
$<$<CONFIG:Debug>:LAB_DEBUG_DIAGNOSTICS>
```

从内向外读。内层 `$<CONFIG:Debug>` 判断当前构建配置是否为 Debug，匹配时得到 `1`，否则得到 `0`。外层 `$<条件:内容>` 根据这个结果决定是否给出宏名。

| 构建配置 | 内层结果 | 外层结果 |
| --- | --- | --- |
| Debug | `1` | `LAB_DEBUG_DIAGNOSTICS` |
| Release | `0` | 空字符串 |

用 `target_compile_definitions(lab_version INTERFACE ...)` 声明这条要求后，编译使用方 `lab_probe` 的 `main.cpp` 时，只有 Debug 配置会从这条规则得到该宏。

**打卡复查。** 在同一个 Visual Studio 构建目录分别构建 Debug、Release。两条编译 `main.cpp` 的命令中，仅 Debug 命令含 `LAB_DEBUG_DIAGNOSTICS`。两个程序均输出 `LAB v4!`，只有 Debug 程序继续输出 `Diagnostics enabled`。

<a id="lesson-16"></a>

## 第 16 课：让版本头文件把 C++17 要求传给应用

[本课练习](../02-targets/06-interface-compile-features/README.md)

`lab::version()` 现在返回 `std::string_view`。使用这个类型的头文件应直接包含 `<string_view>`，这样调用方先包含什么头文件都不会影响类型声明是否可见。打卡复查时补上了这个包含指令。

```cmake
target_compile_features(lab_version INTERFACE cxx_std_17)
```

`lab_version` 是纯头文件目标。编译 `main.cpp` 时，编译器会读到版本函数的定义，所以编译 `lab_probe` 需要至少 C++17。它用 `PRIVATE` 链接 `lab_version`，仍会消费这项要求。

**打卡复查。** 用 VS 2022 在新的构建目录设置 `-DCMAKE_CXX_STANDARD=14`，构建 Debug 的 `lab_probe`。MSVC 编译 `main.cpp` 时使用 `/std:c++17`，编译 `diagnostics.cpp` 和 `status.cpp` 时仍用 `/std:c++14`。运行结果如下。

```text
LAB v4!
Diagnostics enabled
```

<a id="lesson-17"></a>

## 第 17 课 · 让中间库传递公共头文件的 C++17 要求

[本课练习](../02-targets/07-public-version-dependency/README.md)

源码注释里记下的判断是：`PRIVATE lab_version` 让 `lab_status` 自己收到版本头文件的搜索路径和 C++17 要求。打卡复查时先保留这个写法，以 C++14 为基线构建 Debug。`lab_status.lib` 成功生成；编译应用时，`main.cpp` 包含的 `status.h` 找不到 `lab/version.h`，报 C1083。

复查时助手把中间库的声明改为 `target_link_libraries(lab_status PUBLIC lab_core lab_version)`。应用仍然只链接 `lab_status`。两个目标都会编译包含 `status.h` 的源码，因此都需要版本接口。生成的 Debug 工程设置如下。

| 目标 | 修复前 | 修复后 |
| --- | --- | --- |
| lab_core | C++14 | C++14 |
| lab_status | C++17 | C++17 |
| lab_probe | C++14 | C++17 |

再次构建成功。程序输出 `LAB v4!` 和 `Diagnostics enabled`，说明控制诊断调用的 Debug 宏也沿这条依赖传到了应用。

<a id="lesson-18"></a>

## 第 18 课 · 把 C++17 版本依赖收回到库的实现

[本课练习](../02-targets/08-private-version-implementation/README.md)

本次由助手把改法写进源码。`status.h` 只用 `std::string` 声明返回类型。`status.cpp` 包含版本头文件，取得 `std::string_view` 后在库内构造返回的字符串。这样 `lab_status` 可以私有链接 `lab_version`，应用读到的声明也可以用 C++14 编译。

Debug 宏随版本依赖一起收回到库内，所以判断移入 `print_status()`，应用直接调用该函数。打卡时以 `-DCMAKE_CXX_STANDARD=14` 重新配置，Debug 和 Release 编译命令中，`main.cpp` 均使用 `/std:c++14`，`status.cpp` 均使用 `/std:c++17`。两版都输出 `LAB v4!`，仅 Debug 多输出一行 `Diagnostics enabled`。
