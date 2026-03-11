cmake_minimum_required (VERSION 3.10)

set(GLFW_BUILD_WAYLAND ON)
set(GLFW_INCLUDE_VULKAN ON)
#set(GLFW_VULKAN_STATIC ON)
add_subdirectory("glfw")
add_subdirectory("entt")

add_subdirectory("VulkanMemoryAllocator")