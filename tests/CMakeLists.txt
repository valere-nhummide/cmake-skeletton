set(TARGET ${PROJECT_NAME}-test)

add_executable(${TARGET} example.cpp)

target_include_directories(${TARGET}
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)

target_link_libraries(${TARGET} PRIVATE ${PROJECT_NAME} doctest::doctest_with_main)
