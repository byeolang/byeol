CMAKE_MINIMUM_REQUIRED(VERSION 3.14)

include(FetchContent)

message("building ${CMAKE_CURRENT_SOURCE_DIR}...")

#   In fact, this lists shows like REVERSED stack diagram.
#   it depicts the exactly dependencies for which program should be come first.
#   The faster, The lower on Stack diagram.
add_subdirectory(core)
IF(NOT CMAKE_SYSTEM_NAME STREQUAL Windows)
    IF(NOT EMSCRIPTEN)
        add_subdirectory(test)
    ENDIF(NOT EMSCRIPTEN)
ENDIF(NOT CMAKE_SYSTEM_NAME STREQUAL Windows)
add_subdirectory(frontend)

IF(NOT EMSCRIPTEN)
    add_subdirectory(bundle)

    # the package carries every library byeol needs, so that it works on its own.
    FetchContent_GetProperties(indep_dep SOURCE_DIR indepSourceDir)
    FetchContent_GetProperties(stela_dep SOURCE_DIR stelaSourceDir)
    FetchContent_GetProperties(flagStacker_dep SOURCE_DIR flagStackerSourceDir)
    by_package(
        TARGETS indep clog meta memlite stela flagStacker core byeol
        HEADER_DIRS
            ${BY_MODULE_DIR}
            ${indepSourceDir}/module
            ${stelaSourceDir}/module
            ${flagStackerSourceDir}/module
        DIRECTORIES ${BY_POD_OUTPUT_DIRECTORY})
ENDIF(NOT EMSCRIPTEN)
