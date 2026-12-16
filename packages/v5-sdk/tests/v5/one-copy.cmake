# Checks that a program has one copy of a function it calls from C and C++, which every call goes to, and no copy of one
# it doesn't call: tools such as v5gdb redirect a function by patching it while the program runs.
execute_process(COMMAND "${NM}" "${PROGRAM}" OUTPUT_VARIABLE symbols COMMAND_ERROR_IS_FATAL ANY)
string(REGEX MATCHALL "[^\n]* vexSystemTimeGet\n" copies "${symbols}")
list(LENGTH copies count)
if(NOT count EQUAL 1)
    message(FATAL_ERROR "${PROGRAM} has ${count} copies of vexSystemTimeGet, not 1")
endif()
if(symbols MATCHES " vexDeviceMotorVoltageSet\n")
    message(FATAL_ERROR "${PROGRAM} has vexDeviceMotorVoltageSet, which it doesn't call")
endif()

execute_process(COMMAND "${OBJDUMP}" -d "${PROGRAM}" OUTPUT_VARIABLE code COMMAND_ERROR_IS_FATAL ANY)
foreach(caller time_from_a time_from_b main)
    string(REGEX MATCH "<${caller}>:\n([^\n]+\n)+" body "${code}")
    if(NOT body MATCHES "<vexSystemTimeGet>")
        message(FATAL_ERROR "${caller} in ${PROGRAM} doesn't call vexSystemTimeGet, so it was inlined")
    endif()
endforeach()
