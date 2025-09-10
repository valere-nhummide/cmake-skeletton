cmake_minimum_required(VERSION 3.20)

set(PROJECT_NAME "myproject")
project(
  ${PROJECT_NAME}
  VERSION 0.1
  LANGUAGES CXX)

# Determine whether this is a standalone project or included by other projects
set(MYPROJECT_STANDALONE_PROJECT OFF)
if(CMAKE_CURRENT_SOURCE_DIR STREQUAL CMAKE_SOURCE_DIR)
  set(MYPROJECT_STANDALONE_PROJECT ON)
endif()

# Establish the project options
option(MYPROJECT_BUILD_SAMPLES "Set to ON to build samples" ${MYPROJECT_STANDALONE_PROJECT})
option(MYPROJECT_BUILD_TESTS "Set to ON to build tests" ${MYPROJECT_STANDALONE_PROJECT})
option(MYPROJECT_USE_SANITIZER "Build and link with specified sanitizer.\
                                 Choices are: Address, Fuzzer, Thread, Undefined, Leak, Memory" "")

set(CMAKE_MODULE_PATH ${CMAKE_MODULE_PATH} "${CMAKE_CURRENT_SOURCE_DIR}/cmake")

set(CMAKE_CXX_FLAGS_DEBUG "-g -O0")
add_link_options($<$<STREQUAL:"${CMAKE_BUILD_TYPE}","Debug">:-rdynamic>)
set(CMAKE_CXX_FLAGS_RELWITHDEBINFO "-g -O3")
add_link_options(
  $<$<STREQUAL:"${CMAKE_BUILD_TYPE}","RelWithDebInfo">:-rdynamic>)
set(CMAKE_CXX_FLAGS_RELEASE "-g -O3 -DNDEBUG")

add_compile_options($<$<STREQUAL:"${MYPROJECT_USE_SANITIZER}","Address">:-fsanitize=address>)
add_link_options($<$<STREQUAL:"${MYPROJECT_USE_SANITIZER}","Address">:-fsanitize=address>)

add_compile_options($<$<STREQUAL:"${MYPROJECT_USE_SANITIZER}","Fuzzer">:-fsanitize=fuzzer,address>)
add_link_options($<$<STREQUAL:"${MYPROJECT_USE_SANITIZER}","Fuzzer">:-fsanitize=fuzzer,address>)

add_compile_options($<$<STREQUAL:"${MYPROJECT_USE_SANITIZER}","Thread">:-fsanitize=thread>)
add_link_options($<$<STREQUAL:"${MYPROJECT_USE_SANITIZER}","Thread">:-fsanitize=thread>)

add_compile_options($<$<STREQUAL:"${MYPROJECT_USE_SANITIZER}","Undefined">:-fsanitize=undefined>)
add_link_options($<$<STREQUAL:"${MYPROJECT_USE_SANITIZER}","Undefined">:-fsanitize=undefined>)

add_compile_options($<$<STREQUAL:"${MYPROJECT_USE_SANITIZER}","Leak">:-fsanitize=leak>)
add_link_options($<$<STREQUAL:"${MYPROJECT_USE_SANITIZER}","Leak">:-fsanitize=leak>)

add_compile_options($<$<STREQUAL:"${MYPROJECT_USE_SANITIZER}","Memory">:-fsanitize=memory>)
add_link_options($<$<STREQUAL:"${MYPROJECT_USE_SANITIZER}","Memory">:-fsanitize=memory>)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED YES)
set(CMAKE_CXX_EXTENSIONS ON)

add_subdirectory(externals)

add_compile_options(-Wall)
add_compile_options(-Weffc++)
add_compile_options(-Werror)
add_compile_options(-Werror=type-limits)
add_compile_options(-Wextra)
add_compile_options(-Wfloat-conversion)
add_compile_options(-Wformat=2)
add_compile_options(-Wno-error=deprecated-declarations)
add_compile_options(-Wno-missing-field-initializers)
add_compile_options(-Wshadow)

add_library(${PROJECT_NAME} INTERFACE)
target_include_directories(
  ${PROJECT_NAME} INTERFACE $<BUILD_INTERFACE:${PROJECT_SOURCE_DIR}/include>
  $<INSTALL_INTERFACE:include>)

if(MYPROJECT_BUILD_SAMPLES)
  add_subdirectory(apps/samples)
endif()

if(MYPROJECT_BUILD_TESTS)
  add_subdirectory(tests)
endif()
