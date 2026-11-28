# Embed the same RGB565 portrait tiles in the firmware, native and web simulators.
set(portrait_atlas "${CMAKE_CURRENT_LIST_DIR}/portraits.rgb565")
set_property(DIRECTORY APPEND PROPERTY CMAKE_CONFIGURE_DEPENDS "${portrait_atlas}")
file(READ "${portrait_atlas}" portrait_hex HEX)
string(LENGTH "${portrait_hex}" portrait_hex_length)
if(NOT portrait_hex_length EQUAL 1638400)
    message(FATAL_ERROR "Expected four 320×320 RGB565 portraits in ${portrait_atlas}")
endif()
string(REGEX REPLACE "(..)(..)(..)(..)(..)(..)(..)(..)"
       "0x\\2\\1,0x\\4\\3,0x\\6\\5,0x\\8\\7,\n" portrait_words "${portrait_hex}")
file(GENERATE OUTPUT "${CMAKE_CURRENT_BINARY_DIR}/character_pixels.h"
     CONTENT "/* Generated from portraits.rgb565. */\nstatic const uint16_t character_pixels[] = {\n${portrait_words}};\n")
unset(portrait_hex)
unset(portrait_words)
