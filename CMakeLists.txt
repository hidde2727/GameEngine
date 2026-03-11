cmake_minimum_required (VERSION 3.10)

set(GameEngineFlags -freflection -std=c++26 -stdlib=libc++ -freflection-latest)
set(GameEngineLibraryFlags -stdlib=libc++)
function(EnableReflection _project)

    IF(CMAKE_CXX_COMPILER_ID STREQUAL "Clang")
        message("Enabling reflection")
        target_compile_options(${_project} PUBLIC ${GameEngineFlags})
        target_link_options(${_project} PUBLIC ${GameEngineFlags})
    ELSE()
        message("This CMakeLists.txt does not now how to activate reflection in the currently selected kit")
    ENDIF()

endfunction()

add_subdirectory("shared")
add_subdirectory("resourcePipeline")
# add_subdirectory("runtime")