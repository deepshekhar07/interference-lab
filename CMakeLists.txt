cmake_minimum_required(VERSION 3.16)
project(InterferenceLab VERSION 0.1 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
if(NOT CMAKE_BUILD_TYPE)
  set(CMAKE_BUILD_TYPE Release)
endif()

# ---- FFTW (double precision) ----
find_package(FFTW3 CONFIG QUIET)
if(FFTW3_FOUND)
  set(FFTW_LIB FFTW3::fftw3)
else()
  find_path(FFTW_INCLUDE_DIR fftw3.h REQUIRED)
  find_library(FFTW_LIBRARY NAMES fftw3 libfftw3-3 REQUIRED)
  add_library(fftw3_imported INTERFACE)
  target_include_directories(fftw3_imported INTERFACE ${FFTW_INCLUDE_DIR})
  target_link_libraries(fftw3_imported INTERFACE ${FFTW_LIBRARY})
  set(FFTW_LIB fftw3_imported)
endif()

# ---- Core library ----
add_library(optics_core
  src/field.cpp
  src/propagator.cpp
  src/beam.cpp
  src/image_io.cpp
  src/iris.cpp
  src/slit.cpp
  src/thin_lens.cpp
  src/bench.cpp
)
target_include_directories(optics_core PUBLIC include)
target_link_libraries(optics_core PUBLIC ${FFTW_LIB})
if(MSVC)
  target_compile_definitions(optics_core PUBLIC _USE_MATH_DEFINES)  # M_PI on Windows
endif()

# ---- Examples ----
add_executable(gaussian_beam examples/gaussian_beam.cpp)
target_link_libraries(gaussian_beam PRIVATE optics_core)

# ---- Tests ----
enable_testing()
add_executable(test_gaussian tests/test_gaussian.cpp)
target_link_libraries(test_gaussian PRIVATE optics_core)
add_test(NAME gaussian_beam_spreading COMMAND test_gaussian)

add_executable(test_airy tests/test_airy.cpp)
target_link_libraries(test_airy PRIVATE optics_core)
add_test(NAME airy_disk COMMAND test_airy)
