cmake_minimum_required(VERSION 3.20)
project(MicShield-CPP LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(MicShield-CPP
    src/main.cpp
    src/Security.cpp
    src/CRC32.cpp
    src/KeyAdminValidate.cpp
)
if (WIN32)
  target_link_libraries(MicShield-CPP PRIVATE winhttp)
endif()
