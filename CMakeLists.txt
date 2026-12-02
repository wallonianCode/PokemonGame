cmake_minimum_required(VERSION 3.14)

# GLAD is written in C
project(PokemonEngine LANGUAGES C CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


# Compile C++ code using the C++20 language standard
set(CMAKE_CXX_STANDARD 20)
# Do not allow CMake to spontaneously decay to an older standards as the one specified.
set(CMAKE_CXX_STANDARD_REQUIRED ON)
# Use standard C++ compiler modes rather than compiler-specific extensions, where the compiler
# supports that extension.
set(CMAKE_CXX_EXTENSIONS OFF)

include(FetchContent)

# request a particular version.
# This is a protection mechanism against possible target pointing to 
# the wrong library on your computer or elsewhere.
find_package(glfw3 3.5 QUIET)

#[[
  Has a usable target named glfw already been registered with CMake?
  A target does not necessarily originate from a locally installed library.
  It could have been:
      - Imported from an installed package.
      - Created by another subproject
      - Created by FetchContent
      - Defined directly in this file 
  A target is a build component.
  A target might have properties 
      - an include directory may be associated to it
      - an option indicating specific requirements, for ex. a C++ std
  These requirements might be then forwarded to an executable:
  -> target_link_libraries(executable.exe PRIVATE glfw)
  These usage requirements are gonna be evaluated during the build process:
  -> cmake --build build

  Checking for a target is better than seeking the package on the computer,
  because the package might use another target configuration and not make 
  glfw available under this name.

  If you test for the existence of the package on the system, in any case 
  cmake is gonna seek a Cmake target on its package configuration, so it is 
  better to simply seek the target.

  Note that this guard does not guarantee that an eventual underlying 
  library is valid, compatible, or usable.

  In this case we have to rely on the build process to expose further 
  build or configuration problems.
]]
if (NOT TARGET glfw)
    # The shallow Git clone reduces download size
    FetchContent_Declare(
        glfw
        GIT_REPOSITORY https://github.com/glfw/glfw.git
        GIT_TAG        3.5.1
        GIT_SHALLOW    TRUE
    )



    # Remove unnecessary GLFW targets from the download.
    set(GLFW_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_TESTS OFF CACHE BOOL "" FORCE)
    set(GLFW_BUILD_DOCS OFF CACHE BOOL "" FORCE)

    # Download the source if necessary
    # Processes glfw's own CMakeLists files
    #   -> consequently, its targets are available in our project's 
    #      build system. After that, these targets might be linked 
    #      against our executable.
    FetchContent_MakeAvailable(glfw)

    get_target_property(GLFW_TYPE glfw TYPE)

    get_target_property(
        GLFW_INCLUDES
        glfw
        INTERFACE_INCLUDE_DIRECTORIES
    )

    message(STATUS "GLFW target type: ${GLFW_TYPE}")
    message(STATUS "GLFW include directories: ${GLFW_INCLUDES}")
endif()


# Download GLAD 2
# GLAD give access to OpenGL functions otherwise not available through 
# the OpenGL Windows/Linux API.
# OpenGL functions such as glClear(), glCreateShader() and 
# glBindVertexArray() through function pointers loaded from the 
# graphics driver.
FetchContent_Declare(
    glad
    GIT_REPOSITORY https://github.com/Dav1dde/glad.git
    GIT_TAG        v2.0.8
    GIT_SHALLOW    TRUE
)

FetchContent_MakeAvailable(glad)

# Include GLAD's CMake integration, which is located in the cmake 
# directory of glad project.
add_subdirectory("${glad_SOURCE_DIR}/cmake" glad_cmake)

# Generate an OpenGL 3.3 Core Profile loader
#[[
    GLAD is the code generator and Cmake integration
    GLAD is a function loader for OpenGL: it retrieves the memory addresses 
    of functions provided by an external library or system at runtime and makes 
    them available to your application through function pointers.
    glad_add_library() tells GLAD which OpenGL API to generate,
    which options to enable, and how to expose the generated code 
    as a CMake target.

    - glad_gl_core_33:  name of the CMake target that GLAD will create.
      (arbitrarily chosen)
    - STATIC: the library type.
        -> Static lib: code is incorporated into the executable during linking.
        -> Shared lib: code resides in a separate dynamic library loaded at runtime.
        -> Module: a dynamically loadable module, typically used for plugins
        -> Interface: target that provides its own usage requirements but does not 
                      compile its own library.
    - REPRODUCIBLE: option that controls how GLAD obtains the OpenGL specifications
                    used to generate its code.
                    The OpenGL specifications in question define which 
                    functions, constants, types & extensions belong to each API version.
                    REPRODUCIBLE: GLAD is not allowed to fetch the latest specifications from 
                                  Khronos when generating its source files.
                                  Instead, the specifications bundled with GLAD are used.
    - LOADER: generate the runtime function-loading mechanism.
              
]]
glad_add_library(
    glad_gl_core_33
    STATIC
    REPRODUCIBLE
    LOADER
    API gl:core=3.3
)


# Windows runtime settings for GoogleTest
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG v1.18.0
)

# Include GoogleMock
FetchContent_MakeAvailable(googletest)

# Enables CTest testing support in the build directory
enable_testing()



# PokemonGame is a logical executable target.
# The actual executable will be created during the build process.
add_library(PokemonGame
            PokemonGame/src/Core/Application.cpp
            PokemonGame/src/Game/Game.cpp
            PokemonGame/src/Input/Input.cpp
            PokemonGame/src/Platform/Window.cpp
            PokemonGame/src/Renderer/Renderer.cpp)




# Let the PokemonGame implementation files find their headers and propagates 
# the include directories to the test targets that link against PokemonGame.
#[[
    target_include_directories() : 
        - tells CMake which directories the compiler should search while 
          processing the #include directives.
           -> the compiler receives the equivalent of -I "C:/.../PokemonGame/include"
    PUBLIC: this is a visibility level. 
            Apply this to this target and propagate to dependent targets.
         -> Ex: PokemonGameTests depends on the usage requirements of PokemonGame.
    The include directory becomes part of the target's interface and is inherited 
    by targets that depend on it.
]]
target_include_directories(PokemonGame PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/PokemonGame/include
)  


# W4: Enable all warnings, including level 4 warnings, which are the most verbose and include warnings about code that is not necessarily incorrect but may indicate potential issues or bad practices.
# WX: Treat all warnings as errors, which means that if the compiler generates any warnings, the build will fail. This is useful for enforcing strict code quality standards and ensuring that all warnings are addressed before the code is considered complete.
#-Werror can make builds fail after compiler upgrades introduce new warnings, so it is not used in production code.

#-Wall: Enable all the commonly used warning messages that are considered important for catching potential issues in the code.
#-Wextra: Enable additional warning messages that are not included in -Wall but are still useful for catching potential issues.
#-Wpedantic: Enforce strict compliance with the C++ standard and generate warnings for any code that does not conform to the standard. This can help catch potential issues related to non-standard code or compiler-specific extensions.
target_compile_options(PokemonGame PRIVATE 
    $<$<CXX_COMPILER_ID:MSVC>:/W4>
    $<$<CXX_COMPILER_ID:GNU,Clang>:-Wall -Wextra -Wpedantic>
)


# Defining build targets
add_executable(app PokemonGame/src/main.cpp)   

target_link_libraries(PokemonGame
    PUBLIC
        glfw
        glad_gl_core_33
)

target_link_libraries(app
    PRIVATE
        PokemonGame
)

# cmake -S . -B build-gcc
#[[ 
    = runs the cmake build-generator
    
    reads the contents of this file
    identify C++ compiler/build environment
    download and configure GoogleTest (if FetchContent() is used)
    generate the build files in the build directory.

    --> to be run again every time you change the CMakeList.txt file

    explicitely select GCC and GNU Makefiles: 

        cmake -S . -B build-gcc -G "MinGW Makefiles" 
        -DCMAKE_CXX_COMPILER="C:/msys64/ucrt64/bin/g++.exe"

    S: source directory

]]

#[[cmake -S . -B build-gcc `
    -G "MinGW Makefiles" `
    -DCMAKE_CXX_COMPILER="C:/msys64/ucrt64/bin/g++.exe" `
    -DCMAKE_PREFIX_PATH="C:/msys64/ucrt64"

    explicitely tells cmake to make use of the local installation 
    in msys64 rather than downloading it.
]]

# cmake --build build-gcc --config Debug
#[[
    compiles the targets defined in this file along with their dependencies

    --build: build a build directory
    build  : the directory containing your generated build files
    --config Debug: selects the Debug configuration
        -> Includes debugging symbols, enables fewer compiler optimizations that may 
           clutter the debugging process by changing how the code executes.

    The other option is --config release

    -clean-first: cleans the build directory before building the targets. 
                This ensures that any previous build artifacts are removed, 
                and the build starts from a clean state. 
                This can be useful when you want to ensure that the build 
                is not affected by any previous builds or changes in the source code.
                Without this option, CMake will only rebuild the targets that have 
                changed since the last build, which can be faster but may not catch 
                all issues if there are dependencies between targets.
]]

# ctest --test-dir build-gcc --output-on-failure
#[[
    executes the tests registered with CTest and prints details about failures.

    --verbose flag: see individual test cases and their output, even if they pass. 
]]

# ctest --test-dir build-gcc -R **pattern**
#[[
	runs tests defined by **pattern**
]]


#[[
    cmake -B .\build\ -LAH | Select-String "CMAKE_GENERATOR:"

    This command lists all cache variables, included the advanced ones,
    together with their descriptions. Then select out of them the 
    CMAKE_GENERATOR.

    -L: List cached CMake variables
    -A: Include advanced variables in the listing.
    -H: Include help descriptions for the variables.

    In this case, this command does not necessarily give any answer back:
    CMAKE_GENERATOR is not necessarily displayed in that listing because 
    it is a special generator-selection variable rather than an ordinary 
    cached configuration variable.
]]

#[[
  cmake -S . -B build-ninja -G Ninja -DCMAKE_BUILD_TYPE=Debug

  -> Configure the Ninja build.
]]

