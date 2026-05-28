cmake_minimum_required(VERSION 3.16)
project(render_client)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# Build SDL as part of your project
file(GLOB SRC_FILES
    src/*.cpp
)

add_executable(client
    main.cpp
    ${SRC_FILES}
)
target_include_directories(client PRIVATE
    include
)
if(WIN32)


elseif(UNIX)

    add_subdirectory(libs/linux/SDL)
    target_link_libraries(client PRIVATE SDL2)
endif()
