
cmake_minimum_required(VERSION 3.16)

project(LibraryManagementSystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Find dependencies
find_package(Drogon CONFIG REQUIRED)
# if(NOT Drogon_FOUND)
#     include(FetchContent)
#     FetchContent_Declare(
#         Drogon
#         GIT_REPOSITORY https://github.com/drogonframework/drogon.git
#         GIT_TAG v1.9.11
#     )
#     FetchContent_MakeAvailable(Drogon)
# endif()
find_package(unofficial-sqlite3 CONFIG REQUIRED)

# Build the application
add_executable(library
    src/main.cpp
    src/Database.cpp
    src/user.cpp
    src/book.cpp
)

# Header files
target_include_directories(library
    PRIVATE include
)

# Link libraries
target_link_libraries(library
    PRIVATE
        Drogon::Drogon
        unofficial::sqlite3::sqlite3
)
