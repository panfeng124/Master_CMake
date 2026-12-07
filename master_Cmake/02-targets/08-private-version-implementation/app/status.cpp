#include <lab/status.h>
#include <lab/diagnostics.h>
#include <lab/version.h>

std::string lab::status_version() {
    // version() 返回 C++17 的 string_view，在库内复制成调用方拥有的字符串。
    return std::string{version()};
}

void print_status() {
    // lab_status 从 lab_version 收到 Debug 宏，因此在这里决定是否输出诊断。
#ifdef LAB_DEBUG_DIAGNOSTICS
    print_diagnostics();
#endif
}
