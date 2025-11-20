add_executable(test_vll test_vll.c)
target_link_libraries(test_vll orchestrator)
add_test(NAME test_vll 
         COMMAND test_vll)
