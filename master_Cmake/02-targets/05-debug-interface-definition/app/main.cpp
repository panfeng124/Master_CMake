#include <iostream>
#include <lab/diagnostics.h>
#include <lab/version.h>

int main() {
    std::cout << "LAB " << lab::version() << "!\n";
#ifdef LAB_DEBUG_DIAGNOSTICS
    print_diagnostics();
#endif
}
