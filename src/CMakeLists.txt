add_executable(toralizer
    toralizer.c
)

target_link_libraries(toralizer PRIVATE ws2_32)
set_target_properties(toralizer PROPERTIES
    C_STANDARD 11
    LINKER_LANGUAGE C
)
