cmake_minimum_required (VERSION 3.10)

add_subdirectory("lib")

add_executable(ResourcePipeline

"src/EntryPoint.cpp"
"src/Application.h"
"src/Application.cpp"
"src/CommandArgs.h"
"src/CommandArgs.cpp"

"src/ttf/FontParser.h"
"src/ttf/FontParser.cpp"
"src/ttf/InstructionExecutor.h"
"src/ttf/InstructionExecutor.cpp"

"src/RectanglePacker.h"
"src/RectanglePacker.cpp"
)
target_include_directories(ResourcePipeline PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")

# Reflection
EnableReflection(ResourcePipeline)
# Shared sources:
LinkToGameEngineShared(ResourcePipeline)

# GLSL compiler
target_link_libraries(ResourcePipeline PRIVATE glslang glslang-default-resource-limits)
target_include_directories(ResourcePipeline PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/lib/glslang")
