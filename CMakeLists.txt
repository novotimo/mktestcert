cmake_minimum_required(VERSION 4.1)
project(mktestcert)

include(FetchContent)

FetchContent_Declare(
  yaml-cpp
  GIT_REPOSITORY https://github.com/jbeder/yaml-cpp.git
  GIT_TAG 0.8.0
)
FetchContent_MakeAvailable(yaml-cpp)

find_package(OpenSSL REQUIRED)

add_executable(mktestcert main.cpp)

target_link_libraries(mktestcert PUBLIC yaml-cpp::yaml-cpp OpenSSL::Crypto)
