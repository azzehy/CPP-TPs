# CMakeList.txt : CMake project for TP1_CPP, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (TP1_CPP "main.cpp" "mah" "Vector.cpp" "Vector.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET TP1_CPP PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
