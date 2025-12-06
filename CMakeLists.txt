cmake_minimum_required(VERSION 3.10)
project(Laba4_OS)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

add_library(crossplatform STATIC src/crossplatform.cpp)

add_library(pi1 SHARED src/pi1.cpp)
add_library(pi2 SHARED src/pi2.cpp)
add_library(translation1 SHARED src/translation1.cpp)
add_library(translation2 SHARED src/translation2.cpp)

add_executable(program1 src/program1.cpp)
add_executable(program2 src/program2.cpp)

target_link_libraries(program1 pi1 translation1)
target_link_libraries(program2 crossplatform)

if(WIN32)
    target_link_libraries(program2)
    set_target_properties(pi1 pi2 translation1 translation2
        PROPERTIES
        OUTPUT_NAME "pi1"
        RUNTIME_OUTPUT_NAME "pi1"
        PREFIX ""
        SUFFIX ".dll"
    )
    
    set_target_properties(pi1 PROPERTIES OUTPUT_NAME "pi1" RUNTIME_OUTPUT_NAME "pi1")
    set_target_properties(pi2 PROPERTIES OUTPUT_NAME "pi2" RUNTIME_OUTPUT_NAME "pi2")
    set_target_properties(translation1 PROPERTIES OUTPUT_NAME "translation1" RUNTIME_OUTPUT_NAME "translation1")
    set_target_properties(translation2 PROPERTIES OUTPUT_NAME "translation2" RUNTIME_OUTPUT_NAME "translation2")
else()
    target_link_libraries(program2 dl)
    set_target_properties(pi1 pi2 translation1 translation2
        PROPERTIES
        OUTPUT_NAME "pi1"
        PREFIX "lib"
        SUFFIX ".so"
    )
    
    set_target_properties(pi1 PROPERTIES OUTPUT_NAME "pi1")
    set_target_properties(pi2 PROPERTIES OUTPUT_NAME "pi2")
    set_target_properties(translation1 PROPERTIES OUTPUT_NAME "translation1")
    set_target_properties(translation2 PROPERTIES OUTPUT_NAME "translation2")
endif()

set_target_properties(program1 program2
    PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}
)

add_custom_command(TARGET pi1 pi2 translation1 translation2 POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E make_directory ${CMAKE_BINARY_DIR}/libs
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:pi1> ${CMAKE_BINARY_DIR}/libs/
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:pi2> ${CMAKE_BINARY_DIR}/libs/
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:translation1> ${CMAKE_BINARY_DIR}/libs/
    COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_FILE:translation2> ${CMAKE_BINARY_DIR}/libs/
)