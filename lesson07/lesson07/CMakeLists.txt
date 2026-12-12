# CMakeList.txt : CMake project for lesson07, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (lesson07 "lesson07.cpp" "lesson07.h" "RawBuffer.h" "RawBuffer.cpp" "Sensor.h" "SensorFailure.h" "SensorManager.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET lesson07 PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
