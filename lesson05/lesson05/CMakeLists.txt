# CMakeList.txt : CMake project for lesson05, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (lesson05 "lesson05.cpp" "lesson05.h" "Vec2.h" "Vec2.cpp" "Calculator.h" "Calculator.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET lesson05 PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
