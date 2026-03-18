cmake_minimum_required (VERSION 3.10)

add_library("GameEngineShared"

"src/util/PCH.h"
"src/util/PCH.cpp"

"src/util/Log.h"
"src/util/Log.cpp"
"src/util/Hashing.h"
"src/util/Hashing.cpp"
"src/util/TemplateConcepts.h"
"src/util/BitMask.h"
"src/util/Endianess.h"
"src/util/Endianess.cpp"
"src/util/FileManager.h"
"src/util/FileManager.cpp"
"src/util/WeirdPointer.h"
"src/util/VectorStreamBuffer.h"
"src/util/Reflection.h"
"src/util/Strings.h"

"src/util/math/Vec2D.h"
"src/util/math/Vec3D.h"
"src/util/math/Area.h"
"src/util/math/EquationSolvers.h"
"src/util/math/Math.h"
"src/util/math/PI.h"
"src/util/math/Matrix.h"

"src/util/serialization/Serialization.h"
"src/util/serialization/JSON.h"
"src/util/serialization/Binary.h"
"src/util/serialization/ClassStructure.h"
"src/util/serialization/CommandArgs.h"

"lib/stb/stb_image.h"
)
target_include_directories(GameEngineShared PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/src")
target_include_directories(GameEngineShared PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/")

# Reflection
EnableReflection(GameEngineShared)

add_subdirectory("lib")

# Simple filewatcher:
target_link_libraries(GameEngineShared PRIVATE efsw-static)
target_include_directories(GameEngineShared PUBLIC "${CMAKE_CURRENT_SOURCE_DIR}/include/")



function(LinkToGameEngineShared _target)

target_link_libraries(${_target} PRIVATE GameEngineShared)
target_include_directories(${_target} PUBLIC "$<TARGET_PROPERTY:GameEngineShared,INCLUDE_DIRECTORIES>")

endfunction()