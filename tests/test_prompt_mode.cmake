if(NOT DEFINED AGENT_BINARY)
    message(FATAL_ERROR "AGENT_BINARY is required.")
endif()

execute_process(
    COMMAND "${AGENT_BINARY}" --prompt "hello from test"
    RESULT_VARIABLE result
    OUTPUT_VARIABLE output
    ERROR_VARIABLE error_output
)

if(NOT result EQUAL 0)
    message(FATAL_ERROR "Prompt mode failed with code ${result}\nSTDERR:\n${error_output}\nSTDOUT:\n${output}")
endif()

string(FIND "${output}" "[agent] I heard: hello from test" token_pos)
if(token_pos EQUAL -1)
    message(FATAL_ERROR "Prompt output mismatch.\nSTDOUT:\n${output}\nSTDERR:\n${error_output}")
endif()
