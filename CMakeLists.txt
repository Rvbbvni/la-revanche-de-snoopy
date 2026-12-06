cmake_minimum_required(VERSION 4.4)
project(la-revanche-de-snoopy C)

set(CMAKE_C_STANDARD 11)

add_executable(snoopy_game
    src/main.c
    src/game.c
    src/snoopy.c
    src/ball.c
    src/level.c
    src/menu.c
    src/save.c
    src/console_utils.c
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

if(CMAKE_C_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(snoopy_game PRIVATE -Wall -Wextra)
elseif(MSVC)
    target_compile_options(snoopy_game PRIVATE /W4)
endif()

# Keep a copy of levels/ next to the built executable as a fallback
add_custom_command(TARGET snoopy_game POST_BUILD
    COMMAND "${CMAKE_COMMAND}" -E copy_directory
            "${CMAKE_CURRENT_SOURCE_DIR}/levels"
            "$<TARGET_FILE_DIR:snoopy_game>/levels"
    COMMENT "Syncing levels/ into build directory"
)
