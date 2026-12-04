#pragma once

#include <lab/version.h>

namespace lab {
inline std::string_view status_version() { return version(); }
}

void print_status();
