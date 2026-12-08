# CMakeList.txt : CMake project for lesson03, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (lesson03 "lesson03.cpp" "lesson03.h" "Scores.h" "Scores.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET lesson03 PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
