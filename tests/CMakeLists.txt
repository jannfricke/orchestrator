add_executable(test_vll test_vll.c)
target_link_libraries(test_vll orchestrator)
add_test(NAME test_vll 
         COMMAND test_vll)

add_executable(test_hash_map test_hash_map.c)
target_link_libraries(test_hash_map orchestrator)
add_test(NAME test_hash_map
         COMMAND test_hash_map)

add_executable(test_hash_table test_hash_table.c)
target_link_libraries(test_hash_table orchestrator)
add_test(NAME test_hash_table
         COMMAND test_hash_table)

add_executable(test_hash_set test_hash_set.c)
target_link_libraries(test_hash_set orchestrator)
add_test(NAME test_hash_set
         COMMAND test_hash_set)
