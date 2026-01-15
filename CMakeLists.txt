cmake_minimum_required(VERSION 3.0 FATAL_ERROR)
project(pytorch_autograd_demo)

# Find the PyTorch package
find_package(Torch REQUIRED)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${TORCH_CXX_FLAGS}")

# Add executable
add_executable(autograd_demo main.cpp Descriptor.cpp SineMatrix.cpp)

# Link against libtorch
target_link_libraries(autograd_demo "${TORCH_LIBRARIES}")

# Enable C++17
set_property(TARGET autograd_demo PROPERTY CXX_STANDARD 17)
