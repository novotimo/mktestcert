cmake_minimum_required(VERSION 3.14)
project(mktestcert)

include(FetchContent)

# cxxopts
FetchContent_Declare(
  cxxopts
  GIT_REPOSITORY https://github.com/jarro2783/cxxopts.git
  GIT_TAG        v3.3.1
)
FetchContent_MakeAvailable(cxxopts)

# OpenSSL
find_package(OpenSSL REQUIRED)

add_executable(mktestcert main.cpp)

target_link_libraries(mktestcert PRIVATE cxxopts OpenSSL::Crypto)
