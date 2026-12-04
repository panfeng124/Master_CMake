#include <iostream>
#include <lab/status.h>

int main() {
    std::cout << "LAB " << lab::status_version() << "!\n";
#ifdef LAB_DEBUG_DIAGNOSTICS
    print_status();
#endif
}
