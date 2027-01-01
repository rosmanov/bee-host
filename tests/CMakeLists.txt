# Unit tests. Enabled with -DBUILD_TESTING=ON; run with `ctest`.
# Tests compile the needed sources directly: beectl.c and json-patch.c define
# main() and can't be linked into a test executable.

function(beectl_add_test name)
  add_executable(${name} ${name}.c ${ARGN})
  target_include_directories(${name} PRIVATE
    "${CMAKE_SOURCE_DIR}/src"
    ${BEECTL_CJSON_INCLUDE_DIRS}
    ${BEECTL_LIBUV_INCLUDE_DIRS}
  )
  target_compile_definitions(${name} PRIVATE
    PROJECT_VERSION="${PROJECT_VERSION}-${PACKAGE_RELEASE}"
    PROJECT_DESCRIPTION="${PROJECT_DESCRIPTION}"
    PROJECT_COPYRIGHT="test"
    PROJECT_LICENSE="${PROJECT_LICENSE}"
    PROJECT_BUILD_TYPE="$<CONFIG>"
  )
  target_link_libraries(${name} PRIVATE
    ${BEECTL_LIBUV_LIBRARIES}
    ${BEECTL_CJSON_LIBRARIES}
  )
  if(UNIX AND NOT APPLE)
    target_link_libraries(${name} PRIVATE pthread dl)
  endif()
  set_property(TARGET ${name} PROPERTY C_STANDARD 11)
  beectl_apply_sanitizers(${name})
  if(BEECTL_EXTERNAL_TARGETS)
    add_dependencies(${name} ${BEECTL_EXTERNAL_TARGETS})
  endif()
  add_test(NAME ${name} COMMAND ${name})
endfunction()

beectl_add_test(test_str ${CMAKE_SOURCE_DIR}/src/str.c)
beectl_add_test(test_io
  ${CMAKE_SOURCE_DIR}/src/io.c
  ${CMAKE_SOURCE_DIR}/src/str.c
  ${CMAKE_SOURCE_DIR}/src/mkstemps.c
  ${CMAKE_SOURCE_DIR}/src/basename.c
)
