cmake_minimum_required(VERSION 3.20)
project(PS5UploadPlayXboxCore LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Keep the first ported component host-buildable. It shares the exact Play Room PadState and wire
# format from apps/play, so controller work cannot silently drift from the upstream protocol.
add_library(ps5upload_xbox_input src/input_bridge.cpp src/session_protocol.cpp src/media_queue.cpp)
target_include_directories(ps5upload_xbox_input PUBLIC include ../../apps/play/src/core)
target_compile_options(ps5upload_xbox_input PRIVATE -Wall -Wextra -Werror)

add_executable(ps5upload_xbox_input_tests tests/input_bridge_tests.cpp)
target_link_libraries(ps5upload_xbox_input_tests PRIVATE ps5upload_xbox_input)
enable_testing()
add_test(NAME ps5upload_xbox_input_tests COMMAND ps5upload_xbox_input_tests)
