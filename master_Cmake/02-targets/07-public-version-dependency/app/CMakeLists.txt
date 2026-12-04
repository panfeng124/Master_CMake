set(LAB_VERBOSE ON)

add_library(lab_version INTERFACE)
target_include_directories(lab_version INTERFACE version/include)
target_compile_definitions(lab_version INTERFACE
    "$<$<CONFIG:Debug>:LAB_DEBUG_DIAGNOSTICS>"
)
target_compile_features(lab_version INTERFACE cxx_std_17)

add_library(lab_core STATIC diagnostics.cpp)
target_include_directories(lab_core PUBLIC include)

add_library(lab_status STATIC status.cpp)
# status.h 包含版本头文件，使用方也需要它的搜索路径和 C++17 要求。
target_link_libraries(lab_status PUBLIC lab_core lab_version)

add_executable(lab_probe main.cpp)
target_link_libraries(lab_probe PRIVATE lab_status)

message(STATUS "inner:" ${LAB_VERBOSE})

if (LAB_VERBOSE)
    target_compile_definitions(lab_core PRIVATE LAB_VERBOSE)
endif ()
