#include <iostream>
#include <lab/status.h>

int main() {
    std::cout << "LAB " << lab::status_version() << "!\n";
    print_status();
}
