# CMake generated Testfile for 
# Source directory: /home/huesos/oslab4
# Build directory: /home/huesos/oslab4/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(test_program1_integral "/home/huesos/oslab4/build/bin/program1")
set_tests_properties(test_program1_integral PROPERTIES  WORKING_DIRECTORY "/home/huesos/oslab4/build/bin" _BACKTRACE_TRIPLES "/home/huesos/oslab4/CMakeLists.txt;103;add_test;/home/huesos/oslab4/CMakeLists.txt;0;")
add_test(test_integral_command "bash" "-c" "echo '1 0 3.14 0.01' | /home/huesos/oslab4/build/bin/program1 | grep -q 'Результат'")
set_tests_properties(test_integral_command PROPERTIES  _BACKTRACE_TRIPLES "/home/huesos/oslab4/CMakeLists.txt;109;add_test;/home/huesos/oslab4/CMakeLists.txt;0;")
add_test(test_program2_switch "/home/huesos/oslab4/build/bin/program2")
set_tests_properties(test_program2_switch PROPERTIES  WORKING_DIRECTORY "/home/huesos/oslab4/build/bin" _BACKTRACE_TRIPLES "/home/huesos/oslab4/CMakeLists.txt;115;add_test;/home/huesos/oslab4/CMakeLists.txt;0;")
