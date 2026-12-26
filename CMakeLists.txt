#    BoidsSimulator - A simple flocking simulation.
#    Copyright (C) 2026  AstraDreamers
#
#    This program is free software: you can redistribute it and/or modify
#    it under the terms of the GNU General Public License as published by
#    the Free Software Foundation, either version 3 of the License, or
#    (at your option) any later version.
#
#    This program is distributed in the hope that it will be useful,
#    but WITHOUT ANY WARRANTY; without even the implied warranty of
#    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#    GNU General Public License for more details.
#
#    You should have received a copy of the GNU General Public License
#    along with this program.  If not, see <https://www.gnu.org/licenses/>.

cmake_minimum_required(VERSION 4.0)

project(BoidsSimulator
		LANGUAGES CXX
		VERSION 1.0
)


# -----------------
# Set C++26/CMake Features
# -----------------

set(CMAKE_CXX_STANDARD 				26)
set(CMAKE_CXX_STANDARD_REQUIRED 	ON)
set(CMAKE_CXX_EXTENSIONS 			OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS 	ON)


# ----------------------------------
# Static & Dynamic Linking Configure
# ----------------------------------

set(BUILD_SHARED_LIBS		OFF	CACHE BOOL "" FORCE)
set(SFML_STATIC_LIBRARIES	ON	CACHE BOOL "" FORCE)


# --------------------
# Other Configurations
# --------------------

set(MBEDTLS_THREADING_C 		ON 	CACHE BOOL "" FORCE)
set(MBEDTLS_THREADING_PTHREAD 	ON 	CACHE BOOL "" FORCE)
set(SFML_BUILD_NETWORK 			OFF CACHE BOOL "" FORCE)


# ---------------------------
# External Projects Importing
# ---------------------------

include(FetchContent)

FetchContent_Declare(
		sfml
		GIT_REPOSITORY 	https://github.com/SFML/SFML.git
		GIT_TAG 		3.1.0
		GIT_SHALLOW 	ON
)

FetchContent_MakeAvailable(sfml)


# ---------------------
# Resource Files Adding
# ---------------------

include("${CMAKE_CURRENT_SOURCE_DIR}/cmake/CMakeRC.cmake")

file(GLOB_RECURSE ASSET_FILES CONFIGURE_DEPENDS
		"${CMAKE_CURRENT_SOURCE_DIR}/assets/*"
)

cmrc_add_resource_library(
		assets
		ALIAS		assets::rc
		NAMESPACE	assets

		${ASSET_FILES}
)


# -------------------
# Source Files Adding
# -------------------

add_executable(${PROJECT_NAME}
		src/core/core.c++
		src/manager/ui/slider.c++
		src/manager/manager_entity.c++
		src/manager/manager_ui.c++
		src/main.c++
)

target_include_directories(${PROJECT_NAME} PRIVATE
		include/
)


# -------------------------
# Compile & Linking Options
# -------------------------

if(CMAKE_BUILD_TYPE STREQUAL "Debug" AND CMAKE_CXX_COMPILER_ID MATCHES "Clang|GNU")
	target_compile_options(BoidsSimulator PRIVATE
			-Wall
			-Wextra
			-Wshadow
			-Wconversion
			-fsanitize=address,undefined
			-Wsign-conversion
			-Wnull-dereference
			-Wdouble-promotion
			-Wformat=2
			-Wimplicit-fallthrough
			-Wnon-virtual-dtor
			-Wold-style-cast
			-Woverloaded-virtual
	)
  	
	target_link_options(BoidsSimulator PRIVATE
			-fsanitize=address,undefined
	)
endif()

if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE
			/W4
			/permissive-
			$<$<CONFIG:Debug>:/Zi>
			$<$<CONFIG:Release>:/O2>
			$<$<CONFIG:Release>:/fp:fast>
    )

    target_link_options(${PROJECT_NAME} PRIVATE
			$<$<CONFIG:Debug>:/DEBUG>
			$<$<CONFIG:Release>:/SUBSYSTEM:WINDOWS>
    )
else()
	target_compile_options(${PROJECT_NAME} PRIVATE
			$<$<CONFIG:Debug>:-g>
			$<$<CONFIG:Release>:-O3>
			$<$<CONFIG:Release>:-ffast-math>
			-Wall
			-Wextra
			-m64
	)

	target_link_options(${PROJECT_NAME} PRIVATE
			-static-libgcc
			-static-libstdc++
			-m64
	)

	if(WIN32)
		target_link_options(${PROJECT_NAME} PRIVATE
				-static
				$<$<CONFIG:Release>:-mwindows>
		)
	endif()
endif()

target_link_libraries(${PROJECT_NAME} PRIVATE
		# SFML Linking
		SFML::Graphics
		SFML::Audio
		SFML::Window
		SFML::System

		# Embedding Assets
		assets::rc

		# MinGW GitHub Actions
		$<$<BOOL:${MINGW}>:stdc++exp>
)
