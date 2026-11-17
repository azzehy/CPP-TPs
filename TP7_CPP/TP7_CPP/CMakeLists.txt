# CMakeList.txt : CMake project for TP7_CPP, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (TP7_CPP "TP7_CPP.cpp" "TP7_CPP.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET TP7_CPP PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
