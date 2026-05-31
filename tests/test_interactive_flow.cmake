if(NOT DEFINED AGENT_BINARY)
    message(FATAL_ERROR "AGENT_BINARY is required.")
endif()

if(NOT DEFINED INTERACTIVE_INPUT)
    message(FATAL_ERROR "INTERACTIVE_INPUT is required.")
endif()

execute_process(
    COMMAND "${AGENT_BINARY}"
    INPUT_FILE "${INTERACTIVE_INPUT}"
    RESULT_VARIABLE result
    OUTPUT_VARIABLE output
    ERROR_VARIABLE error_output
)

if(NOT result EQUAL 0)
    message(FATAL_ERROR "Interactive run failed with code ${result}\nSTDERR:\n${error_output}\nSTDOUT:\n${output}")
endif()

set(expected_tokens
    "shirley_ai_agent started. Type 'help' for commands."
    "Agent status: ready (local deterministic mode)."
    "Agent name: agent"
    "Prompt history size: 0"
    "[agent] I heard: hello"
    "1. hello"
    "Agent name updated: Shirley"
    "[Shirley] I heard: hi again"
    "2. hi again"
    "Prompt history cleared."
    "(history is empty)"
    "Goodbye."
)

foreach(token IN LISTS expected_tokens)
    string(FIND "${output}" "${token}" token_pos)
    if(token_pos EQUAL -1)
        message(FATAL_ERROR "Missing expected token: ${token}\nSTDOUT:\n${output}\nSTDERR:\n${error_output}")
    endif()
endforeach()
