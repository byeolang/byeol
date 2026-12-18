message("┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓")
message("┃ 📦 setting packaging commands ┃")
message("┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛")

# by_get_platform returns the os and the cpu of this build in the words package names use:
# `linux`, `macos` or `win`, and `x64` or `arm64`. WebAssembly builds give `wasm` and an
# empty cpu. Library packages use `linux`, not `ubuntu`: `ubuntu` is for installers such
# as `.deb`.
function(by_get_platform OUT_OS OUT_ARCH)
    if(EMSCRIPTEN)
        set(${OUT_OS} "wasm" PARENT_SCOPE)
        set(${OUT_ARCH} "" PARENT_SCOPE)
        return()
    endif()

    if(CMAKE_SYSTEM_NAME STREQUAL Darwin)
        set(_by_os "macos")
    elseif(CMAKE_SYSTEM_NAME STREQUAL Windows)
        set(_by_os "win")
    elseif(CMAKE_SYSTEM_NAME STREQUAL Linux)
        set(_by_os "linux")
    else()
        string(TOLOWER "${CMAKE_SYSTEM_NAME}" _by_os)
    endif()

    string(TOLOWER "${CMAKE_SYSTEM_PROCESSOR}" _by_arch)
    if(_by_arch MATCHES "^(x86_64|amd64|x64)$")
        set(_by_arch "x64")
    elseif(_by_arch MATCHES "^(aarch64|arm64)$")
        set(_by_arch "arm64")
    endif()

    set(${OUT_OS} "${_by_os}" PARENT_SCOPE)
    set(${OUT_ARCH} "${_by_arch}" PARENT_SCOPE)
endfunction()

# _by_package_platform returns the `<os>-<arch>` part of a package name.
function(_by_package_platform OUT_PLATFORM)
    by_get_platform(_by_os _by_arch)
    if(_by_arch STREQUAL "")
        set(${OUT_PLATFORM} "${_by_os}" PARENT_SCOPE)
        return()
    endif()
    set(${OUT_PLATFORM} "${_by_os}-${_by_arch}" PARENT_SCOPE)
endfunction()

# by_package defines what goes into the release package of the top-level project and
# configures CPack to zip it as `<NAME>-<os>-<arch>[-portable].zip`.
#
# Example:
# by_package(
#     TARGETS indep
#     HEADER_DIRS ${BY_MODULE_DIR}
# )
#
# Then, after building:
#   cpack --config <build dir>/CPackConfig.cmake -C Release
#
# Package layout:
#   <package name>/
#     binaries of TARGETS   executables, shared libraries, import libraries (.lib)
#     include/              headers from HEADER_DIRS, keeping their directory structure
#     DIRECTORIES, FILES
#     CHANGELOGS.md README.md LICENSE(.md)
#
# Required arguments:
# - `TARGETS`: targets to ship. Include dependency targets too (for example `indep` in
#   stela), so that the package works on its own.
#
# Optional arguments:
# - `NAME`: package base name. Defaults to `PROJECT_NAME`.
# - `FILE_NAME`: the whole name of the zip and of its top folder, without `.zip`, in
#   place of `<NAME>-<os>-<arch>`. Use it when the name has to follow another format,
#   such as byeol's toolchain names. Not with `PORTABLE`.
# - `HEADER_DIRS`: directories whose `*.hpp`, `*.h` and `*.inl` files are shipped under
#   `include/`. The directory itself is not part of the path: `module/indep/def.hpp`
#   in `HEADER_DIRS module` becomes `include/indep/def.hpp`.
# - `HEADER_EXCLUDES`: directory names skipped inside `HEADER_DIRS`. Defaults to `test`.
# - `DIRECTORIES`: extra directories copied to the package root as they are.
# - `FILES`: extra files copied to the package root.
# - `DOCS`: documents copied to the package root. Defaults to `CHANGELOGS.md`,
#   `README.md` and `LICENSE` or `LICENSE.md` in `BY_ROOT_DIR`, all of them required.
# - `PORTABLE`: appends `-portable` to the package name. Use it for standalone builds.
#
# It does nothing when the project is not the top-level project, such as a dependency
# fetched by another repository. The including repository packages it instead.
function(by_package)
    set(options PORTABLE)
    set(oneValueArgs NAME FILE_NAME)
    set(multiValueArgs TARGETS HEADER_DIRS HEADER_EXCLUDES DIRECTORIES FILES DOCS)
    cmake_parse_arguments(ARG "${options}" "${oneValueArgs}" "${multiValueArgs}" ${ARGN})

    if(ARG_UNPARSED_ARGUMENTS)
        message(FATAL_ERROR "by_package: unknown arguments: ${ARG_UNPARSED_ARGUMENTS}")
    endif()
    if(NOT ARG_TARGETS)
        message(FATAL_ERROR "by_package: TARGETS is required")
    endif()

    if(NOT CMAKE_SOURCE_DIR STREQUAL PROJECT_SOURCE_DIR)
        message(STATUS "by_package: skipped, ${PROJECT_NAME} is not the top-level project")
        return()
    endif()

    get_property(_by_packaged GLOBAL PROPERTY BY_PACKAGE_DEFINED)
    if(_by_packaged)
        message(FATAL_ERROR "by_package: it should be called only once per project")
    endif()
    set_property(GLOBAL PROPERTY BY_PACKAGE_DEFINED TRUE)

    if(NOT ARG_NAME)
        set(ARG_NAME "${PROJECT_NAME}")
    endif()
    if(NOT DEFINED ARG_HEADER_EXCLUDES)
        set(ARG_HEADER_EXCLUDES test)
    endif()

    if(NOT ARG_DOCS)
        foreach(_by_doc CHANGELOGS.md README.md)
            if(NOT EXISTS "${BY_ROOT_DIR}/${_by_doc}")
                message(FATAL_ERROR "by_package: ${BY_ROOT_DIR}/${_by_doc} is required")
            endif()
            list(APPEND ARG_DOCS "${BY_ROOT_DIR}/${_by_doc}")
        endforeach()

        if(EXISTS "${BY_ROOT_DIR}/LICENSE.md")
            list(APPEND ARG_DOCS "${BY_ROOT_DIR}/LICENSE.md")
        elseif(EXISTS "${BY_ROOT_DIR}/LICENSE")
            list(APPEND ARG_DOCS "${BY_ROOT_DIR}/LICENSE")
        else()
            message(FATAL_ERROR "by_package: ${BY_ROOT_DIR}/LICENSE or LICENSE.md is required")
        endif()
    endif()

    # everything is installed into its own component, so that install rules of
    # dependencies (googletest, for example) never leak into the package.
    set(_by_component by_package)

    foreach(_by_target IN LISTS ARG_TARGETS)
        if(NOT TARGET ${_by_target})
            message(FATAL_ERROR "by_package: ${_by_target} is not a target")
        endif()

        # binaries sit side by side in the package, so they find each other relatively.
        # the rpath is replaced, not appended: an absolute one such as /usr/local/lib
        # could load another installed copy instead of the packaged one.
        # this changes the installed copies only; binaries in bin/ keep their build rpath.
        # link directories outside the build tree, such as bin/, are not added either:
        # they are paths of the build machine.
        set_property(TARGET ${_by_target} PROPERTY INSTALL_RPATH_USE_LINK_PATH FALSE)
        if(APPLE)
            set_property(TARGET ${_by_target} PROPERTY INSTALL_RPATH "@loader_path")
        elseif(UNIX)
            set_property(TARGET ${_by_target} PROPERTY INSTALL_RPATH "$ORIGIN")
        endif()
    endforeach()

    install(TARGETS ${ARG_TARGETS}
        RUNTIME DESTINATION . COMPONENT ${_by_component}
        LIBRARY DESTINATION . COMPONENT ${_by_component}
        ARCHIVE DESTINATION . COMPONENT ${_by_component})

    set(_by_header_excludes)
    foreach(_by_exclude IN LISTS ARG_HEADER_EXCLUDES)
        list(APPEND _by_header_excludes PATTERN "${_by_exclude}" EXCLUDE)
    endforeach()
    foreach(_by_dir IN LISTS ARG_HEADER_DIRS)
        if(NOT IS_DIRECTORY "${_by_dir}")
            message(FATAL_ERROR "by_package: header directory not found: ${_by_dir}")
        endif()
        install(DIRECTORY "${_by_dir}/" DESTINATION include COMPONENT ${_by_component}
            FILES_MATCHING
                PATTERN "*.hpp"
                PATTERN "*.h"
                PATTERN "*.inl"
                ${_by_header_excludes})
    endforeach()

    foreach(_by_dir IN LISTS ARG_DIRECTORIES)
        if(NOT IS_DIRECTORY "${_by_dir}")
            message(FATAL_ERROR "by_package: directory not found: ${_by_dir}")
        endif()
        install(DIRECTORY "${_by_dir}" DESTINATION . COMPONENT ${_by_component})
    endforeach()

    if(ARG_FILES OR ARG_DOCS)
        install(FILES ${ARG_FILES} ${ARG_DOCS} DESTINATION . COMPONENT ${_by_component})
    endif()

    if(ARG_FILE_NAME)
        if(ARG_PORTABLE)
            message(FATAL_ERROR "by_package: FILE_NAME already is the whole name; drop PORTABLE")
        endif()
        set(_by_file_name "${ARG_FILE_NAME}")
    else()
        _by_package_platform(_by_platform)
        set(_by_file_name "${ARG_NAME}-${_by_platform}")
        if(ARG_PORTABLE)
            string(APPEND _by_file_name "-portable")
        endif()
    endif()

    set(CPACK_GENERATOR ZIP)
    set(CPACK_PACKAGE_NAME "${ARG_NAME}")
    if(DEFINED BY_VER_MAJOR)
        set(CPACK_PACKAGE_VERSION "${BY_VER_MAJOR}.${BY_VER_MINOR}.${BY_VER_PATCH}")
    endif()
    set(CPACK_PACKAGE_FILE_NAME "${_by_file_name}")
    set(CPACK_INCLUDE_TOPLEVEL_DIRECTORY ON)
    # package only our component of this build tree.
    set(CPACK_INSTALL_CMAKE_PROJECTS "${CMAKE_BINARY_DIR};${PROJECT_NAME};${_by_component};/")
    # keep CPack's staging directory in the build tree, whichever directory cpack runs from.
    set(CPACK_PACKAGE_DIRECTORY "${CMAKE_BINARY_DIR}")
    set(CPACK_OUTPUT_FILE_PREFIX "${CMAKE_BINARY_DIR}/package")
    include(CPack)

    message(STATUS "by_package: ${_by_file_name}.zip with ${ARG_TARGETS}")
endfunction()
