# CMakeList.txt : CMake project for lesson06, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (lesson06 "lesson06.cpp" "lesson06.h" "SensorFailure.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET lesson06 PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
