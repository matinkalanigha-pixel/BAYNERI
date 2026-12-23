cmake_minimum_required(VERSION 3.20)

project(BAYNERI VERSION 2.2.2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(Qt6 6.2 REQUIRED COMPONENTS Core Widgets)

add_library(bayneri_core
    src/binary_converter_core.cpp
    include/binary_converter_core.h
)

target_include_directories(bayneri_core
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(bayneri_core
    PUBLIC
        Qt6::Core
)

add_executable(BAYNERI
    src/main.cpp
    src/main_window.cpp
    include/main_window.h
)

target_link_libraries(BAYNERI
    PRIVATE
        bayneri_core
        Qt6::Widgets
)

include(CTest)
if(BUILD_TESTING)
    add_executable(BAYNERI_tests
        tests/test_binary_converter.cpp
    )

    target_link_libraries(BAYNERI_tests
        PRIVATE
            bayneri_core
            Qt6::Core
    )

    add_test(NAME BAYNERI_core_tests COMMAND BAYNERI_tests)

    # Qt Test is optional: core tests and the application can still be built
    # on systems that only install Qt Core and Widgets development components.
    find_package(Qt6 6.2 QUIET COMPONENTS Test)
    if(TARGET Qt6::Test)
        add_executable(BAYNERI_gui_tests
            tests/test_main_window.cpp
            src/main_window.cpp
            include/main_window.h
        )
        set_target_properties(BAYNERI_gui_tests PROPERTIES AUTOMOC ON)
        target_link_libraries(BAYNERI_gui_tests
            PRIVATE
                bayneri_core
                Qt6::Widgets
                Qt6::Test
        )
        add_test(NAME BAYNERI_gui_tests COMMAND BAYNERI_gui_tests)
        set_tests_properties(BAYNERI_gui_tests PROPERTIES
            ENVIRONMENT "QT_QPA_PLATFORM=offscreen"
        )
    else()
        message(STATUS "Qt6 Test was not found; GUI interaction tests are disabled.")
    endif()
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(bayneri_core PRIVATE -Wall -Wextra -Wpedantic)
    target_compile_options(BAYNERI PRIVATE -Wall -Wextra -Wpedantic)
    if(BUILD_TESTING)
        target_compile_options(BAYNERI_tests PRIVATE -Wall -Wextra -Wpedantic)
        if(TARGET BAYNERI_gui_tests)
            target_compile_options(BAYNERI_gui_tests PRIVATE -Wall -Wextra -Wpedantic)
        endif()
    endif()
endif()
