if(NOT DEFINED PROGRAM OR NOT DEFINED ARG1 OR NOT DEFINED ARG2)
    message(FATAL_ERROR "PROGRAM, ARG1 and ARG2 must be provided")
endif()

execute_process(
    COMMAND "${PROGRAM}" "${ARG1}" "${ARG2}"
    RESULT_VARIABLE exit_code
    OUTPUT_VARIABLE stdout
    ERROR_VARIABLE stderr
)

if(exit_code EQUAL 0)
    message(FATAL_ERROR "Expected CLI invocation to fail, but it exited successfully")
endif()

set(combined_output "${stdout}${stderr}")
if(NOT combined_output MATCHES "unexpected extra argument")
    message(FATAL_ERROR
        "CLI failed, but did not report the expected extra-argument diagnostic.\n"
        "Exit code: ${exit_code}\n"
        "Output:\n${combined_output}"
    )
endif()
