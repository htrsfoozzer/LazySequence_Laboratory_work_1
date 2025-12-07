cmake_minimum_required(VERSION 3.26)
project(laba3_1)

set(CMAKE_CXX_STANDARD 17)

add_executable(cliMi
        ui/cliMi.cpp
        ui/ControllerMiImpl.cpp
)

add_executable(tests
        test/testMain.cpp
        test/TestLazySequenceMiImpl.cpp
)
