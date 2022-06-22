cmake_minimum_required(VERSION 3.13)
project(CocktailPro)

set(CMAKE_CXX_STANDARD 11)

# display commands called by cmake
set(CMAKE_VERBOSE_MAKEFILE ON)

include(ExternalProject)
# Includes the Flags cmake file to simplify adding flags to compiler/linker
include(cmake/Flags.cmake)

find_library(TINYXML2_LIBRARY tinyxml2)
if (TINYXML2_LIBRARY MATCHES "NOTFOUND")
    message(STATUS "Could NOT find TinyXML2 (building TinyXML2 internally)")
    # TinyXML2 is not found. Download, build, and install it in the build directory
    set(TINYXML2_DIR ${CMAKE_BINARY_DIR}/tinyxml2)
    externalproject_add(tinyxml2
            URL https://github.com/leethomason/tinyxml2/archive/7.0.1.tar.gz
            PREFIX ${TINYXML2_DIR}
            CMAKE_ARGS
            -DCMAKE_INSTALL_PREFIX=${TINYXML2_DIR}
            -DCMAKE_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}
            -DCMAKE_C_COMPILER=${CMAKE_C_COMPILER}
            -DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}
            -DBUILD_SHARED_LIBS=OFF
            -DBUILD_TESTS=OFF)
else ()
    message(STATUS "Found TinyXML2: ${TINYXML2_LIBRARY}")
endif ()

#[[
    Enable coverage for the given targets, if they are either an executable or a library
    coverage(target1 ...)
#]]
function(coverage)
    if (ARGC EQUAL 0)
        message(FATAL_ERROR "No targets were given")
    endif ()
    foreach (target ${ARGN})
        get_target_property(targetType ${target} TYPE)
        if (targetType STREQUAL "EXECUTABLE" OR targetType MATCHES "LIBRARY")
            addCompilerFlags(--coverage TARGETS ${target})
            if (targetType STREQUAL "EXECUTABLE" OR targetType STREQUAL "SHARED_LIBRARY")
                addLinkerFlags(--coverage TARGETS ${target})
            endif ()

            get_target_property(targetName ${target} NAME)
            # Remove all .gcda files of the target prior building to prevent problems with examine old invalid data
            add_custom_command(TARGET ${target} PRE_BUILD COMMAND find ${CMAKE_BINARY_DIR}/CMakeFiles/${targetName}.dir -name *.gcda -delete)
        endif ()
    endforeach ()
endfunction(coverage)

function(addCompilerWarningFlags)
    if (ARGC EQUAL 0)
        message(FATAL_ERROR "No targets were given")
    endif ()
    addCompilerFlags(-g -Wall -Wextra -pedantic -Wfloat-equal -Wundef -Wcast-align -Wwrite-strings -Wmissing-declarations -Wredundant-decls -Wshadow -Woverloaded-virtual
            GNU -Wlogical-op
            CLANG -Wlogical-op-parentheses
            TARGETS ${ARGN})
endfunction(addCompilerWarningFlags)

#[[
    Links the given target against TinyXML2
    linkTinyXML2(target)
#]]
function(linkTinyXML2 target)
    if (TARGET tinyxml2)
        add_dependencies(${target} tinyxml2)
        target_include_directories(${target} PUBLIC ${TINYXML2_DIR}/include)
        # Add ${CMAKE_FIND_LIBRARY_CUSTOM_LIB_SUFFIX} as suffix to lib, in case the Operating system uses lib32 or lib64 as install directory
        target_link_directories(${target} PUBLIC ${TINYXML2_DIR}/lib64)
        target_link_libraries(${target} 'tinyxml2')
    else ()
        target_link_libraries(${target} ${TINYXML2_LIBRARY})
    endif ()
endfunction(linkTinyXML2)

# ResourceFiles start
include(cmake/CocktailProResource.cmake)

# Resolving absolute (real) paths to prevent misleading relative paths
get_target_property(COCKTAIL_PRO_RESOURCES CocktailProResource SOURCES)
foreach (resource ${COCKTAIL_PRO_RESOURCES})
    get_filename_component(resourceAbsolute ${CMAKE_CURRENT_LIST_DIR}/${resource} REALPATH)
    list(APPEND COCKTAIL_PRO_RESOURCES_ABSOLUTE ${resourceAbsolute})
endforeach ()

# Copying needed resources to the binary directory
add_custom_command(TARGET CocktailProResource COMMAND cp ${COCKTAIL_PRO_RESOURCES_ABSOLUTE} ${CMAKE_BINARY_DIR})

install(FILES ${COCKTAIL_PRO_RESOURCES_ABSOLUTE} TYPE BIN)

# ResourceFiles stop

# Sources start
include(cmake/CocktailProSource.cmake)


# Adds a bunch of flags, enabling some compiler warnings
addCompilerWarningFlags(CocktailProSource)
# Link CocktailProSource against TinyXML2
# linkTinyXML2(CocktailProSource)

# Resources will be copied before building CocktailProSource
add_dependencies(CocktailProSource CocktailProResource)

# Sources stop

#[[
    Links the given target against CocktailProSource
    linkCocktailProSource(target)
#]]
function(linkCocktailProSource target)
    add_dependencies(${target} CocktailProSource)
    target_include_directories(${target} PUBLIC src/main)
    target_link_libraries(${target} CocktailProSource)
endfunction(linkCocktailProSource)

# Doxygen Start
find_package(Doxygen)
if (DOXYGEN_FOUND)
    # Doxygen is installed and a target will be available to generate Doxygen files
    get_target_property(COCKTAIL_PRO_SOURCES CocktailProSource SOURCES)
    doxygen_add_docs(CocktailProDoxygen ${COCKTAIL_PRO_SOURCES} COMMENT "Generating API documentation with Doxygen" WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR})
endif (DOXYGEN_FOUND)
# Doxygen Stop

# gTest start
include(cmake/CocktailProTest.cmake)

# Link CocktailProTest against CocktailProSource
linkCocktailProSource(CocktailProTest)

find_package(GTest)
if (GTEST_FOUND)
    # GTest is installed global
    target_link_libraries(CocktailProTest GTest::GTest GTest::Main)
else ()
    # GTest is not found. Download, build, and install it in the build directory
    set(GOOGLETEST_DIR ${CMAKE_BINARY_DIR}/googletest)
    externalproject_add(googletest
            URL https://github.com/google/googletest/archive/release-1.10.0.tar.gz
            PREFIX ${GOOGLETEST_DIR}
            CMAKE_ARGS
            -DCMAKE_INSTALL_PREFIX=${GOOGLETEST_DIR}
            -DCMAKE_MAKE_PROGRAM=${CMAKE_MAKE_PROGRAM}
            -DCMAKE_C_COMPILER=${CMAKE_C_COMPILER}
            -DCMAKE_CXX_COMPILER=${CMAKE_CXX_COMPILER}
            -DBUILD_GMOCK=OFF)
    add_dependencies(CocktailProTest googletest)

    # Link CocktailProTest against the Library
    target_include_directories(CocktailProTest PUBLIC ${GOOGLETEST_DIR}/include)
    # Add ${CMAKE_FIND_LIBRARY_CUSTOM_LIB_SUFFIX} as suffix to lib, in case the Operating system uses lib32 or lib64 as install directory
    target_link_directories(CocktailProTest PUBLIC ${GOOGLETEST_DIR}/lib64)
    target_link_directories(CocktailProTest PUBLIC ${GOOGLETEST_DIR}/lib)
    target_link_libraries(CocktailProTest gtest gtest_main pthread)
endif ()

# In case you wish to use CTest, testing is enabled and the tests were discovered
include(GoogleTest)
enable_testing()
gtest_discover_tests(CocktailProTest)

install(TARGETS CocktailProTest RUNTIME CONFIGURATIONS ${CMAKE_BUILD_TYPE})
# gTest stop

# CocktailPro start
# Add only the file holding the main function
add_executable(CocktailPro ../src/main/Main.cpp src/main/floatComparator.cpp src/main/floatComparator.h)

# Adds a bunch of flags, enabling some compiler warnings
addCompilerWarningFlags(CocktailPro)
# Link CocktailPro against CocktailProSource
linkCocktailProSource(CocktailPro)

option(RUN_GTESTS "Runs the googletest before building and if at least one of them fails, the executable will not be build" OFF)
if (RUN_GTESTS)
    # Running the googletests before building CocktailPro, if at least one of them fails, the executable will not be build
    add_dependencies(CocktailPro CocktailProTest)
    add_custom_command(TARGET CocktailPro PRE_BUILD COMMAND ${CMAKE_CTEST_COMMAND} --output-on-failure)
endif ()

install(TARGETS CocktailPro RUNTIME CONFIGURATIONS ${CMAKE_BUILD_TYPE})
# CocktailPro stop

# CppCheck Start
find_program(CPPCHECK_EXECUTABLE cppcheck)
if (NOT CPPCHECK_EXECUTABLE MATCHES "NOTFOUND")
    # CppCheck is found and a target will be available to run CppCheck
    get_target_property(COCKTAIL_PRO_SOURCE_SOURCES CocktailProSource SOURCES)
    get_target_property(COCKTAIL_PRO_SOURCES CocktailPro SOURCES)
    list(APPEND COCKTAIL_PRO_SOURCES ${COCKTAIL_PRO_SOURCE_SOURCES})
    add_custom_target(CocktailProCppCheck
            ${CPPCHECK_EXECUTABLE} --suppress=missingIncludeSystem --xml --xml-version=2 --enable=all --language=c++
            --std=c++11 --quiet ${COCKTAIL_PRO_SOURCES} src/main/Main.cpp
    WORKING_DIRECTORY ${CMAKE_CURRENT_LIST_DIR})
endif ()

# CppCheck Stop

option(CODE_COVERAGE "Enable code coverage capability" ON)
# If the build type is debug and CODE_COVERAGE is on, enabling code coverage capability for all targets that are capable of
if (CMAKE_BUILD_TYPE STREQUAL "Debug")
    get_property(targets DIRECTORY PROPERTY BUILDSYSTEM_TARGETS)
    if (targets AND CODE_COVERAGE)
        coverage(${targets})
    endif ()
endif ()