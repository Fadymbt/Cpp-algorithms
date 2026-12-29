# Runs PROGRAM with INPUT on stdin and fails if its output differs from EXPECTED.
execute_process(
  COMMAND ${PROGRAM}
  INPUT_FILE ${INPUT}
  OUTPUT_VARIABLE actual
  RESULT_VARIABLE exit_code)
file(READ ${EXPECTED} expected)
if(NOT exit_code EQUAL 0)
  message(FATAL_ERROR "${PROGRAM} exited with ${exit_code}")
endif()
if(NOT actual STREQUAL expected)
  message(FATAL_ERROR "Output differs.\n--- expected ---\n${expected}\n--- actual ---\n${actual}")
endif()
