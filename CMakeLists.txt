cmake_minimum_required(VERSION 3.16)
project(la-revanche-de-snoopy C)

set(CMAKE_C_STANDARD 99)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(SNOOPY_CORE_SOURCES
    src/game.c
    src/snoopy.c
    src/ball.c
    src/level.c
    src/menu.c
    src/save.c
    src/console_utils.c
)

add_executable(snoopy_game
    src/main.c
    ${SNOOPY_CORE_SOURCES}
    include/constants.h
    include/types.h
    include/console_utils.h
    include/level.h
    include/snoopy.h
    include/ball.h
    include/save.h
    include/menu.h
    include/game.h
)

target_include_directories(snoopy_game PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

add_executable(test_snoopy
    tests/test_snoopy.c
    ${SNOOPY_CORE_SOURCES}
)

target_include_directories(test_snoopy PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(snoopy_game PRIVATE -Wall -Wextra)
    target_compile_options(test_snoopy PRIVATE -Wall -Wextra)
elseif(MSVC)
    target_compile_options(snoopy_game PRIVATE /W4)
    target_compile_options(test_snoopy PRIVATE /W4)
endif()

enable_testing()
add_test(NAME snoopy_tests
    COMMAND test_snoopy
    WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}"
)

# Keep a copy of levels/ next to the built executable as a fallback
add_custom_command(TARGET snoopy_game POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/levels"
            "$<TARGET_FILE_DIR:snoopy_game>/levels"
    COMMENT "Syncing levels/ into build directory"
)
