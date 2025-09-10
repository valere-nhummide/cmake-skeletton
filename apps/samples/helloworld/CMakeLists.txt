set(TARGET ${PROJECT_NAME}-helloworld)

add_executable(${TARGET} src/main.cpp)

target_link_libraries(${TARGET} PRIVATE ${PROJECT_NAME} cxxopts::cxxopts)
