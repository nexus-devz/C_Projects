cmake_minimum_required(VERSION 3.16)

project(LibraryManagementSystem)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SQLite3 REQUIRED)

add_executable(library
    src/main.cpp
    src/Database.cpp
    src/user.cpp
    src/book.cpp
)

target_include_directories(library
    PRIVATE include
)

target_link_libraries(library
    PRIVATE SQLite::SQLite3
)