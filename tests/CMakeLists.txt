find_package(Qt6 QUIET COMPONENTS Test)
if(NOT Qt6Test_FOUND)
    message(STATUS "Qt6::Test not found; skipping unit tests")
    return()
endif()

set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)

function(agentmonitor_add_test name)
    add_executable(${name} ${name}.cpp ${ARGN})
    target_include_directories(${name} PRIVATE ${SRC_DIR})
    target_link_libraries(${name} PRIVATE Qt6::Test Qt6::Network Qt6::Sql)
    add_test(NAME ${name} COMMAND ${name})
endfunction()

agentmonitor_add_test(tst_securityguard ${SRC_DIR}/SecurityGuard.cpp)
agentmonitor_add_test(tst_eventserver ${SRC_DIR}/EventServer.cpp)
agentmonitor_add_test(tst_proxy ${SRC_DIR}/LlmProxyServer.cpp ${SRC_DIR}/SecurityGuard.cpp)
