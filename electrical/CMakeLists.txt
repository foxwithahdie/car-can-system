# Generated Cmake Pico project file

cmake_minimum_required(VERSION 3.13)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Initialise pico_sdk from installed location
# (note this can come from environment, CMake cache etc)

# == DO NOT EDIT THE FOLLOWING LINES for the Raspberry Pi Pico VS Code Extension to work ==
if(WIN32)
    set(USERHOME $ENV{USERPROFILE})
else()
    set(USERHOME $ENV{HOME})
endif()
set(sdkVersion 2.3.1)
set(toolchainVersion 15_2_Rel1)
set(picotoolVersion 2.3.1)
set(picoVscode ${USERHOME}/.pico-sdk/cmake/pico-vscode.cmake)
if (EXISTS ${picoVscode})
    include(${picoVscode})
endif()
# ====================================================================================
set(PICO_BOARD pico2 CACHE STRING "Board type")

# Pull in Raspberry Pi Pico SDK (must be before project)
include(pico_sdk_import.cmake)

project(electrical C CXX ASM)

# Initialise the Raspberry Pi Pico SDK
pico_sdk_init()

# ---- FreeRTOS kernel (Raspberry Pi fork, has the RP2350 ports) ----
# Override with -DFREERTOS_KERNEL_PATH=/path/to/FreeRTOS-Kernel to use a local copy.
if (NOT FREERTOS_KERNEL_PATH AND DEFINED ENV{FREERTOS_KERNEL_PATH})
    set(FREERTOS_KERNEL_PATH $ENV{FREERTOS_KERNEL_PATH})
endif()
if (NOT FREERTOS_KERNEL_PATH)
    include(FetchContent)
    FetchContent_Declare(freertos_kernel
        GIT_REPOSITORY https://github.com/raspberrypi/FreeRTOS-Kernel.git
        GIT_TAG        4f7299d6ea746b27a9dd19e87af568e34bd65b15
        SOURCE_SUBDIR  do-not-add-subdirectory   # we use the port's import script instead
    )
    FetchContent_MakeAvailable(freertos_kernel)
    set(FREERTOS_KERNEL_PATH ${freertos_kernel_SOURCE_DIR})
endif()
include(${FREERTOS_KERNEL_PATH}/portable/ThirdParty/GCC/RP2350_ARM_NTZ/FreeRTOS_Kernel_import.cmake)

# The firmware target is defined in src/CMakeLists.txt
add_subdirectory(src)
