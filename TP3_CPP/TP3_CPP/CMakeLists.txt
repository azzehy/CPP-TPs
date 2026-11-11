# CMakeList.txt : CMake project for TP3_CPP, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (TP3_CPP "main.cpp"  "Vector.cpp" "VectorException.h")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET TP3_CPP PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
