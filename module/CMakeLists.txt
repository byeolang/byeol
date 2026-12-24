CMAKE_MINIMUM_REQUIRED(VERSION 3.14)

include(FetchContent) # requires 3.14

message("building ${CMAKE_CURRENT_SOURCE_DIR}...")

# flagStacker:
#   it brings the stela and indep it was tested with, and core uses those. declaring them here
#   again would only let the versions drift apart.
FetchContent_Declare(
    flagStacker_dep
    SOURCE_SUBDIR build
    GIT_REPOSITORY https://github.com/byeolang/flagStacker/
    GIT_TAG bc93d458ac313cbf0d7035bbc2ea041793551f29
    GIT_SHALLOW FALSE)
FetchContent_MakeAvailable(flagStacker_dep)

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

    set(BY_CHANNEL "release" CACHE STRING "toolchain channel: release or stable")
    by_get_platform(BY_TOOLCHAIN_OS BY_TOOLCHAIN_ARCH)
    set(toolchainName
        "byeol-${BY_VER_MAJOR}.${BY_VER_MINOR}.${BY_VER_PATCH}-${BY_CHANNEL}-${BY_TOOLCHAIN_ARCH}-${BY_TOOLCHAIN_OS}")
    configure_file(toolchain.stela.in ${CMAKE_BINARY_DIR}/toolchain.stela @ONLY)

    by_package(
        FILE_NAME ${toolchainName}
        TARGETS indep clog meta memlite stela flagStacker core byeol
        HEADER_DIRS
            ${BY_MODULE_DIR}
            ${indepSourceDir}/module
            ${stelaSourceDir}/module
            ${flagStackerSourceDir}/module
        DIRECTORIES ${BY_POD_OUTPUT_DIRECTORY}
        FILES ${CMAKE_BINARY_DIR}/toolchain.stela)
ENDIF(NOT EMSCRIPTEN)
