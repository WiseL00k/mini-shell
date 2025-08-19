cmake_minimum_required(VERSION 3.16)
project(mini_shell C)


set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)


add_executable(mini-shell
    src/main.c
    src/parser.c
    src/executor.c
    src/utils.c
    src/history.c
)

target_include_directories(mini-shell
    PRIVATE
    ${PROJECT_SOURCE_DIR}/inc  # 私有头文件，仅对 mini-shell 可见
)

# 链接 readline
find_library(READLINE_LIB readline ncurses)
target_link_libraries(mini-shell ${READLINE_LIB})

# 编译选项：开启警告和调试信息
if (MSVC)
target_compile_options(mini-shell PRIVATE /W4)
else()
target_compile_options(mini-shell PRIVATE -Wall -Wextra -Werror -g)
endif()