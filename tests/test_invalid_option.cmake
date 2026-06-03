if(NOT DEFINED AGENT_BINARY)
    message(FATAL_ERROR "AGENT_BINARY is required.")
endif()

execute_process(
    COMMAND "${AGENT_BINARY}" --invalid-flag
    RESULT_VARIABLE result
    OUTPUT_VARIABLE output
    ERROR_VARIABLE error_output
)

if(result EQUAL 0)
    message(FATAL_ERROR "Expected non-zero exit code for invalid option.\nSTDOUT:\n${output}\nSTDERR:\n${error_output}")
endif()

set(combined_output "${output}\n${error_output}")
string(FIND "${combined_output}" "Unknown option: --invalid-flag" unknown_option_pos)
if(unknown_option_pos EQUAL -1)
    message(FATAL_ERROR "Expected unknown option message.\nSTDOUT:\n${output}\nSTDERR:\n${error_output}")
endif()

string(FIND "${combined_output}" "Usage:" usage_pos)
if(usage_pos EQUAL -1)
    message(FATAL_ERROR "Expected usage output for invalid option.\nSTDOUT:\n${output}\nSTDERR:\n${error_output}")
endif()
