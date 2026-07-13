# CMakeList.txt : CMake project for sfmlpractice, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.14) # Upgraded to 3.14 for FetchContent compatibility

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("sfmlpractice")

# --- SFML FETCH AND CONFIGURATION START ---
include(FetchContent)
FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML
    GIT_TAG        3.0.0
)
FetchContent_MakeAvailable(SFML)
# --- SFML FETCH AND CONFIGURATION END ---

# Add source to this project's executable.
add_executable (sfmlpractice "src/main.cpp"  "include/Ball.h" "src/Ball.cpp" "include/Camera.h" "src/Camera.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET sfmlpractice PROPERTY CXX_STANDARD 20)
endif()

# Link SFML libraries to your project target
target_link_libraries(sfmlpractice PRIVATE sfml-graphics sfml-window sfml-system)

# TODO: Add tests and install targets if needed.
