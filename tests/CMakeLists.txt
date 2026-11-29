function(tagaini_add_test name source)
  add_executable(${name} ${source})
  target_link_libraries(${name} PRIVATE tagaini_core Qt6::Test)
  add_test(NAME ${name} COMMAND ${name})
endfunction()

tagaini_add_test(test_texttools test_texttools.cc)
tagaini_add_test(test_orderedrbtree test_orderedrbtree.cc)
tagaini_add_test(test_searchcommand test_searchcommand.cc)
tagaini_add_test(test_sqliteext test_sqliteext.cc)

add_custom_target(
  build_tests DEPENDS test_texttools test_orderedrbtree test_searchcommand
                      test_sqliteext)
