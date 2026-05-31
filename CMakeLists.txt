cmake_minimum_required(VERSION 3.16)
project(shirley_ai_agent VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(shirley_ai_agent
    src/main.cpp
)

include(CTest)
if(BUILD_TESTING)
    add_test(
        NAME cli_interactive_flow
        COMMAND ${CMAKE_COMMAND}
            -DAGENT_BINARY=$<TARGET_FILE:shirley_ai_agent>
            -DINTERACTIVE_INPUT=${CMAKE_CURRENT_SOURCE_DIR}/tests/fixtures/interactive_input.txt
            -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_interactive_flow.cmake
    )

    add_test(
        NAME cli_prompt_mode
        COMMAND ${CMAKE_COMMAND}
            -DAGENT_BINARY=$<TARGET_FILE:shirley_ai_agent>
            -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_prompt_mode.cmake
    )

    add_test(
        NAME cli_invalid_option
        COMMAND ${CMAKE_COMMAND}
            -DAGENT_BINARY=$<TARGET_FILE:shirley_ai_agent>
            -P ${CMAKE_CURRENT_SOURCE_DIR}/tests/test_invalid_option.cmake
    )
endif()
