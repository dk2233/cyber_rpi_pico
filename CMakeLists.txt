cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.2.0)
set(toolchainVersion 14_2_Rel1)
set(picotoolVersion 2.2.0-a4)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================

set(PICO_BOARD pico CACHE STRING "Board type")
include(pico_sdk_import.cmake)

project(cyber_test C CXX ASM)
pico_sdk_init()

# --- Konfiguracja wolfSSL ---
set(BUILD_SHARED_LIBS OFF CACHE INTERNAL "")
set(WOLFSSL_EXAMPLES OFF CACHE INTERNAL "")
set(WOLFSSL_CRYPTONLY OFF CACHE INTERNAL "")
set(WOLFSSL_CRYPT_TESTS OFF CACHE INTERNAL "")

# Dodajemy podkatalog - wolfSSL skompiluje się sam i znajdzie user_settings.h obok swoich źródeł
add_subdirectory(libs/wolfSSL)
target_include_directories(wolfssl PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_definitions(wolfssl PUBLIC WOLFSSL_USER_SETTINGS)
# --- Definicja Twojego Executable ---
add_executable(cyber_test main.cpp)

pico_set_program_name(cyber_test "cyber_test")
pico_set_program_version(cyber_test "0.1")

pico_enable_stdio_uart(cyber_test 0)
pico_enable_stdio_usb(cyber_test 1)

# Linkowanie (wyłącznie małe litery wolfssl)
target_link_libraries(cyber_test
    pico_stdlib
    pico_rand
    wolfssl
    hardware_dma
    hardware_pio
    hardware_clocks
)

target_include_directories(cyber_test PRIVATE
    ${CMAKE_CURRENT_LIST_DIR}
)

pico_add_extra_outputs(cyber_test)
