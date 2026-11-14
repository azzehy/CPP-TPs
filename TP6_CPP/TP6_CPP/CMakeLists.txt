# CMakeList.txt : CMake project for TP6_CPP, include source and define
# project specific logic here.
#

# Add source to this project's executable.
add_executable (TP6_CPP   "CMatrix.h" "Produits.h" "main.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET TP6_CPP PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.
