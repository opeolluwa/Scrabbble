cmake_minimum_required(VERSION 4.3)
project(scrabble LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include(FetchContent)

FetchContent_Declare(
        nlohmann_json
        GIT_REPOSITORY https://github.com/nlohmann/json.git
        GIT_TAG v3.12.0
        GIT_SHALLOW TRUE
)

FetchContent_Declare(
        sqlite_orm
        GIT_REPOSITORY https://github.com/fnc12/sqlite_orm
        GIT_TAG v1.10
        GIT_SHALLOW TRUE
)

FetchContent_Declare(pace
        GIT_REPOSITORY https://github.com/Konvt/pace
        GIT_TAG v1.4.1
        GIT_SHALLOW TRUE
)

FetchContent_Declare(termcolor
        GIT_REPOSITORY https://github.com/ikalnytskyi/termcolor
        GIT_TAG v2.1.0
)

set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
FetchContent_MakeAvailable(sqlite_orm nlohmann_json pace termcolor)
unset(CMAKE_POLICY_VERSION_MINIMUM)

add_executable(${PROJECT_NAME}
        src/main.cpp
        src/Word.cpp
        src/Dictionary.cpp
        src/Error.cpp
        src/GameState.cpp
        src/Database.cpp
        src/Utils.cpp
        src/GameEngine.cpp
        src/GameEngine.h

)

target_include_directories(${PROJECT_NAME} PRIVATE
        ${CMAKE_SOURCE_DIR}/include
        ${CMAKE_SOURCE_DIR}/src
)


add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/data
        $<TARGET_FILE_DIR:${PROJECT_NAME}>/data
)

find_package(SQLite3 REQUIRED)

target_link_libraries(${PROJECT_NAME} PRIVATE
        sqlite_orm::sqlite_orm
        nlohmann_json
        SQLite3::SQLite3
        pace::pace
        termcolor::termcolor
)