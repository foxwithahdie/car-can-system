add_executable(electrical
        main.c
)

# Put the .elf/.uf2/.bin/etc. at the top of build/ rather than build/src/
set_target_properties(electrical PROPERTIES
        RUNTIME_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}
        ARCHIVE_OUTPUT_DIRECTORY ${PROJECT_BINARY_DIR}
)

pico_set_program_name(electrical "electrical")
pico_set_program_version(electrical "0.1")

# Modify the below lines to enable/disable output over UART/USB
pico_enable_stdio_uart(electrical 0)
pico_enable_stdio_usb(electrical 1)

target_link_libraries(electrical
        pico_stdlib
        FreeRTOS-Kernel-Heap4
)

target_include_directories(electrical PRIVATE
        ${PROJECT_SOURCE_DIR}
        ${PROJECT_SOURCE_DIR}/include
)

pico_add_extra_outputs(electrical)
