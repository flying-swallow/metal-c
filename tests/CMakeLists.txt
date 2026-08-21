# SPDX-License-Identifier: GPL-2.0-or-later

function(metalc_add_test name)
  add_executable(${name} ${name}.c)
  target_link_libraries(${name} PRIVATE metal::c)
  target_include_directories(${name} PRIVATE ${CMAKE_CURRENT_LIST_DIR})
  set_target_properties(${name} PROPERTIES C_EXTENSIONS ON)
  add_test(NAME ${name} COMMAND ${name})
  # Exit code 77 means "no Metal device on this machine", not a failure.
  set_tests_properties(${name} PROPERTIES TIMEOUT 120 SKIP_RETURN_CODE 77)
endfunction()

metalc_add_test(smoke_test)
metalc_add_test(link_all)
