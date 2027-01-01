# This file is part of the Rendering Engine project.
# Author: Alexander Obzherin <alexanderobzherin@gmail.com>
# Copyright (c) 2021-2027 Alexander Obzherin
# Distributed under the terms of the zlib License. See LICENSE.md for details.
cmake_minimum_required(VERSION 3.16)

#set the project name
project(RenderingLibrary VERSION ${VERSION_MAJOR}.${VERSION_MINOR}.${VERSION_PATCH} LANGUAGES CXX)

#set header files
include_directories(${PROJECT_SOURCE_DIR}/Include/)

set(HEADER_FILES
	${PROJECT_SOURCE_DIR}/Include/rendering_engine_export.hpp
	# Windowing system level
	${PROJECT_SOURCE_DIR}/Include/i_window_system.hpp
	${PROJECT_SOURCE_DIR}/Include/standalone_window_system.hpp

	# Application level
	${PROJECT_SOURCE_DIR}/Include/i_application.hpp
	${PROJECT_SOURCE_DIR}/Include/core_application.hpp

	# Renderers
	${PROJECT_SOURCE_DIR}/Include/i_renderer.hpp
	${PROJECT_SOURCE_DIR}/Include/i_renderer_observer.hpp
	${PROJECT_SOURCE_DIR}/Include/vulkan_renderer.hpp
	
	# Render resources manegment
	${PROJECT_SOURCE_DIR}/Include/render_resource_context.hpp
	${PROJECT_SOURCE_DIR}/Include/i_render_resources.hpp
	${PROJECT_SOURCE_DIR}/Include/vulkan_render_resources.hpp
	
	# Material resources manegment
	${PROJECT_SOURCE_DIR}/Include/material_cache.hpp
	${PROJECT_SOURCE_DIR}/Include/material_types.hpp
	${PROJECT_SOURCE_DIR}/Include/material.hpp
	${PROJECT_SOURCE_DIR}/Include/i_material_render_resources.hpp
	${PROJECT_SOURCE_DIR}/Include/vulkan_material_resources.hpp
	
	# Texture resources manegment
	${PROJECT_SOURCE_DIR}/Include/texture_cache.hpp
	${PROJECT_SOURCE_DIR}/Include/i_texture_render_resources.hpp
	${PROJECT_SOURCE_DIR}/Include/vulkan_texture_resources.hpp
	${PROJECT_SOURCE_DIR}/Include/image_data.hpp
	${PROJECT_SOURCE_DIR}/Include/image_data_gpu.hpp
	${PROJECT_SOURCE_DIR}/Include/image_codec_jpeg.hpp
	${PROJECT_SOURCE_DIR}/Include/image_codec_png.hpp
	
	# Mesh resources manegment
	${PROJECT_SOURCE_DIR}/Include/model_cache.hpp
	${PROJECT_SOURCE_DIR}/Include/mesh_data_gpu.hpp
	${PROJECT_SOURCE_DIR}/Include/i_mesh_render_resources.hpp
	${PROJECT_SOURCE_DIR}/Include/vulkan_mesh_resources.hpp
	${PROJECT_SOURCE_DIR}/Include/vertex_declarations.hpp
	${PROJECT_SOURCE_DIR}/Include/mesh.hpp
	${PROJECT_SOURCE_DIR}/Include/model.hpp
	${PROJECT_SOURCE_DIR}/Include/model_material.hpp
	
	# Drawable entities
	${PROJECT_SOURCE_DIR}/Include/spawn_drawables.hpp
	${PROJECT_SOURCE_DIR}/Include/drawable_component.hpp
	${PROJECT_SOURCE_DIR}/Include/drawable_2d.hpp
	${PROJECT_SOURCE_DIR}/Include/drawable_3d.hpp
	${PROJECT_SOURCE_DIR}/Include/quad_2d.hpp
	${PROJECT_SOURCE_DIR}/Include/sprite_2d.hpp
	${PROJECT_SOURCE_DIR}/Include/rectangle_2d.hpp
	${PROJECT_SOURCE_DIR}/Include/circle_2d.hpp
	${PROJECT_SOURCE_DIR}/Include/static_mesh.hpp
	
	# Text rendering system
	${PROJECT_SOURCE_DIR}/Include/font_resources.hpp
	${PROJECT_SOURCE_DIR}/Include/text_renderer.hpp
	${PROJECT_SOURCE_DIR}/Include/text_block_types.hpp
	${PROJECT_SOURCE_DIR}/Include/text_block_processor.hpp
	${PROJECT_SOURCE_DIR}/Include/text_block_2d.hpp
	${PROJECT_SOURCE_DIR}/Include/text_block_3d.hpp
	${PROJECT_SOURCE_DIR}/Include/text_block_billboard.hpp
	${PROJECT_SOURCE_DIR}/Include/texture_atlas_maker.hpp

	# Scene organization
	${PROJECT_SOURCE_DIR}/Include/scene.hpp
	${PROJECT_SOURCE_DIR}/Include/scene_manager.hpp

	# Miscalenous
	${PROJECT_SOURCE_DIR}/Include/vector_definitions.hpp
	${PROJECT_SOURCE_DIR}/Include/camera.hpp
	${PROJECT_SOURCE_DIR}/Include/camera_controller.hpp
	${PROJECT_SOURCE_DIR}/Include/scene_component.hpp
	${PROJECT_SOURCE_DIR}/Include/scene_component_2d.hpp
	${PROJECT_SOURCE_DIR}/Include/camera_2d.hpp

	${PROJECT_SOURCE_DIR}/Include/utility.hpp
	${PROJECT_SOURCE_DIR}/Include/app_time.hpp
	${PROJECT_SOURCE_DIR}/Include/app_clock.hpp
	
	${PROJECT_SOURCE_DIR}/Include/actor.hpp
	${PROJECT_SOURCE_DIR}/Include/actor_2d.hpp
	${PROJECT_SOURCE_DIR}/Include/create_actor_subobject.hpp
	${PROJECT_SOURCE_DIR}/Include/create_actor_2d_subobject.hpp

	${PROJECT_SOURCE_DIR}/Include/logger.hpp

	${PROJECT_SOURCE_DIR}/Include/stats_overlay.hpp
	${PROJECT_SOURCE_DIR}/Include/gizmo.hpp

	${PROJECT_SOURCE_DIR}/Include/color_space.hpp

	# Input Controllers
	${PROJECT_SOURCE_DIR}/Include/input_key.hpp
	${PROJECT_SOURCE_DIR}/Include/input_event.hpp
	${PROJECT_SOURCE_DIR}/Include/input_controller.hpp
	${PROJECT_SOURCE_DIR}/Include/i_touch_backend.hpp
	${PROJECT_SOURCE_DIR}/Include/touch_backend_factory.hpp
	${PROJECT_SOURCE_DIR}/Include/input_key_glfw.hpp
	${PROJECT_SOURCE_DIR}/Include/interaction_router_2d.hpp
	${PROJECT_SOURCE_DIR}/Include/xinput2_touch_backend.hpp

	# Physics
	${PROJECT_SOURCE_DIR}/Include/physical_geometry_definitions.hpp
	${PROJECT_SOURCE_DIR}/Include/physical_geometry_2d.hpp
	${PROJECT_SOURCE_DIR}/Include/rectangle_physical_geometry_2d.hpp
	${PROJECT_SOURCE_DIR}/Include/circle_physical_geometry_2d.hpp
	${PROJECT_SOURCE_DIR}/Include/physical_geometry_factory_2d.hpp
	${PROJECT_SOURCE_DIR}/Include/collision_world_2d.hpp
)

set(RenderingLibrary_INCLUDE_DIRS "${PROJECT_SOURCE_DIR}/Include/")
set(RenderingLibrary_LIBRARIES RenderingEngine)

#set source files
set(SRC_FILES
	# Windowing system level
	${PROJECT_SOURCE_DIR}/Source/standalone_window_system.cpp
	
	# Application level
	${PROJECT_SOURCE_DIR}/Source/core_application.cpp
	
	# Renderers
	${PROJECT_SOURCE_DIR}/Source/vulkan_renderer.cpp

	# Render resources manegment
	${PROJECT_SOURCE_DIR}/Source/vulkan_render_resources.cpp
	
	# Material resources manegment
	${PROJECT_SOURCE_DIR}/Source/material_cache.cpp
	${PROJECT_SOURCE_DIR}/Source/material.cpp
	${PROJECT_SOURCE_DIR}/Source/vulkan_material_resources.cpp
	
	# Texture resources manegment
	${PROJECT_SOURCE_DIR}/Source/texture_cache.cpp
	${PROJECT_SOURCE_DIR}/Source/vulkan_texture_resources.cpp
	${PROJECT_SOURCE_DIR}/Source/image_data.cpp
	${PROJECT_SOURCE_DIR}/Source/image_data_gpu.cpp
	
	# Mesh resources manegment
	${PROJECT_SOURCE_DIR}/Source/model_cache.cpp
	${PROJECT_SOURCE_DIR}/Source/mesh_data_gpu.cpp
	${PROJECT_SOURCE_DIR}/Source/vulkan_mesh_resources.cpp
	${PROJECT_SOURCE_DIR}/Source/mesh.cpp
	${PROJECT_SOURCE_DIR}/Source/model.cpp
	${PROJECT_SOURCE_DIR}/Source/model_material.cpp

	# Drawable entities
	${PROJECT_SOURCE_DIR}/Source/drawable_component.cpp
	${PROJECT_SOURCE_DIR}/Source/drawable_2d.cpp
	${PROJECT_SOURCE_DIR}/Source/drawable_3d.cpp
	${PROJECT_SOURCE_DIR}/Source/quad_2d.cpp
	${PROJECT_SOURCE_DIR}/Source/sprite_2d.cpp
	${PROJECT_SOURCE_DIR}/Source/rectangle_2d.cpp
	${PROJECT_SOURCE_DIR}/Source/circle_2d.cpp
	${PROJECT_SOURCE_DIR}/Source/static_mesh.cpp

	# Text rendering system
	${PROJECT_SOURCE_DIR}/Source/font_resources.cpp
	${PROJECT_SOURCE_DIR}/Source/text_renderer.cpp
	${PROJECT_SOURCE_DIR}/Source/text_block_processor.cpp
	${PROJECT_SOURCE_DIR}/Source/text_block_2d.cpp
	${PROJECT_SOURCE_DIR}/Source/text_block_3d.cpp
	${PROJECT_SOURCE_DIR}/Source/text_block_billboard.cpp
	${PROJECT_SOURCE_DIR}/Source/texture_atlas_maker.cpp

	# Scene organization
	${PROJECT_SOURCE_DIR}/Source/scene.cpp
	${PROJECT_SOURCE_DIR}/Source/scene_manager.cpp

	# Miscalenous
	${PROJECT_SOURCE_DIR}/Source/camera.cpp
	${PROJECT_SOURCE_DIR}/Source/camera_controller.cpp	
	${PROJECT_SOURCE_DIR}/Source/scene_component.cpp
	${PROJECT_SOURCE_DIR}/Source/scene_component_2d.cpp
	${PROJECT_SOURCE_DIR}/Source/camera_2d.cpp

    ${PROJECT_SOURCE_DIR}/Source/utility.cpp
	${PROJECT_SOURCE_DIR}/Source/app_time.cpp
	${PROJECT_SOURCE_DIR}/Source/app_clock.cpp
	
	${PROJECT_SOURCE_DIR}/Source/actor.cpp
	${PROJECT_SOURCE_DIR}/Source/actor_2d.cpp

	${PROJECT_SOURCE_DIR}/Source/logger.cpp

	${PROJECT_SOURCE_DIR}/Source/stats_overlay.cpp
	${PROJECT_SOURCE_DIR}/Source/gizmo.cpp

	${PROJECT_SOURCE_DIR}/Source/color_space.cpp

	# Input Controllers
	${PROJECT_SOURCE_DIR}/Source/input_controller.cpp
	${PROJECT_SOURCE_DIR}/Source/interaction_router_2d.cpp
	
	# Physics
	${PROJECT_SOURCE_DIR}/Source/physical_geometry_2d.cpp
	${PROJECT_SOURCE_DIR}/Source/rectangle_physical_geometry_2d.cpp
	${PROJECT_SOURCE_DIR}/Source/circle_physical_geometry_2d.cpp
	${PROJECT_SOURCE_DIR}/Source/physical_geometry_factory_2d.cpp
	${PROJECT_SOURCE_DIR}/Source/collision_world_2d.cpp
	)
	
if(WIN32)
    list(APPEND SRC_FILES
		${PROJECT_SOURCE_DIR}/Source/touch_backend_factory_Win32.cpp
		)
elseif(UNIX)
	list(APPEND SRC_FILES
		${PROJECT_SOURCE_DIR}/Source/xinput2_touch_backend.cpp
		${PROJECT_SOURCE_DIR}/Source/touch_backend_factory_X11.cpp
	)
endif()

if(DEFINED ENV{VCPKG_ROOT} AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
#  set(CMAKE_TOOLCHAIN_FILE "$ENV{VCPKG_ROOT}/scripts/buildsystems/vcpkg.cmake" CACHE STRING "")
endif()

#add shared library
add_library(RenderingEngine SHARED ${HEADER_FILES} ${SRC_FILES})
target_compile_definitions(RenderingEngine 
							PRIVATE 
							RENDERING_ENGINE_BUILD
							GLFW_INCLUDE_NONE)

#specify the compiling properties
set_target_properties(RenderingEngine PROPERTIES
CXX_STANDARD 17
CXX_STANDARD_REQUIRED ON
)

re_enable_project_warnings(RenderingEngine)

# Engine public headers (visible to SDK user)
target_include_directories(RenderingEngine
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/Include>
        $<INSTALL_INTERFACE:RenderingEngine/RenderingLibrary/Include>
        $<INSTALL_INTERFACE:RenderingEngine/External/glm>
)

if(UNIX AND NOT WIN32)
    target_include_directories(RenderingEngine
        PRIVATE
            ${RE_HARFBUZZ_INCLUDE_DIR}
            ${RE_FREETYPE_INCLUDE_DIR}
			${RE_ASSIMP_INCLUDE_DIR}
			${X11_INCLUDE_DIR}
            ${XINPUT2_INCLUDE_DIR}
    )

    set(RE_JPEG_LINK_TARGET
        ${RE_JPEG_STATIC_LIBRARY}
    )

    set(RE_TEXT_RENDERING_LINK_TARGETS
        ${RE_HARFBUZZ_STATIC_LIBRARY}
        ${RE_FREETYPE_STATIC_LIBRARY}
        ${RE_PNG_STATIC_LIBRARY}
        ZLIB::ZLIB
        Threads::Threads
        m
    )

	set(RE_ASSIMP_LINK_TARGET
        ${RE_ASSIMP_STATIC_LIBRARY}
    )
	set(RE_X11_INPUT_LINK_TARGETS
		${X11_LIBRARIES}
		${XINPUT2_LIBRARY}
	)
else()
    set(RE_JPEG_LINK_TARGET
        JPEG::JPEG
    )

    set(RE_TEXT_RENDERING_LINK_TARGETS
        harfbuzz::harfbuzz
        freetype
        PNG::PNG
    )

	set(RE_ASSIMP_LINK_TARGET
        assimp::assimp
    )
	set(RE_X11_INPUT_LINK_TARGETS "")
endif()

if(NOT WIN32)
target_link_options(RenderingEngine PRIVATE
    "-Wl,--exclude-libs,ALL"
	$<$<CONFIG:Release>:-s>
)
endif()

target_link_libraries(RenderingEngine
    PRIVATE
        Vulkan::Vulkan
        ${RE_GLFW_LINK_TARGET}
        ${RE_JPEG_LINK_TARGET}
        ${RE_TEXT_RENDERING_LINK_TARGETS}
		${RE_ASSIMP_LINK_TARGET}
		${RE_X11_INPUT_LINK_TARGETS}
        glm::glm
        nlohmann_json::nlohmann_json
)