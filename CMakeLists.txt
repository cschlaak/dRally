# dRally -- one build description for Windows (MSVC) and Linux/BSD (GCC/Clang).
#
#   cmake --preset windows            (or: unix)          configure, once
#   cmake --build --preset windows-release                build
#
# Presets (CMakePresets.json): windows / windows-asan, unix / unix-debug /
# unix-asan; build presets <configure preset>-release / -debug. build.cmd wraps
# the Windows ones: build.cmd [Release|Debug|ASan].
#
# Output: every build goes into the one game folder drally/ (next to the game
# files, settings and assets/): Release drally, Debug drally-debug, ASan
# drally-asan (.exe on Windows), with SDL3.dll copied there on Windows and
# libSDL3.so.0 on Linux/BSD (which they look for there first) -- and the relay
# drrelay.
# The game reads its files from the current directory: start it from there.

cmake_minimum_required(VERSION 3.25)
project(dRally LANGUAGES C)

option(DR_MULTIPLAYER "Network games (ENet relay)" ON)
option(DR_CDCHECK "The original disc check (needs an install with DR.IDF)" OFF)
option(DR_ASAN "AddressSanitizer build (drally-asan)" OFF)
option(DR_RELAY "Also build the standalone relay drrelay (into the game folder)" ON)

# the game folder: the game's files (.BPA, settings, assets/) and every build
set(DR_GAME_DIR "${CMAKE_SOURCE_DIR}/drally")

if(NOT CMAKE_CONFIGURATION_TYPES AND NOT CMAKE_BUILD_TYPE)
	set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()

# SDL3: the development package in SDL3-3.4.18/ on Windows (downloaded, not in
# git -- see README.md), the system's (its CMake package, e.g. from
# libsdl3-dev) elsewhere
if(WIN32 AND NOT SDL3_DIR)
	set(SDL3_DIR "${CMAKE_SOURCE_DIR}/SDL3-3.4.18/cmake" CACHE PATH "SDL3's CMake package")
endif()
if(WIN32 AND NOT EXISTS "${SDL3_DIR}/SDL3Config.cmake")
	message(FATAL_ERROR "SDL3 not found in ${SDL3_DIR}: download SDL3-devel-3.4.18-VC.zip from "
		"https://github.com/libsdl-org/SDL/releases/tag/release-3.4.18 and unpack it next to "
		"CMakeLists.txt (giving SDL3-3.4.18/), or pass -DSDL3_DIR=<another SDL3>/cmake.")
endif()
find_package(SDL3 REQUIRED CONFIG)

if(MSVC)
	# no "use strcpy_s" deprecations (defined empty, as ENet's win32.h defines it
	# too); ENet's win32.c uses gethostbyname()
	add_compile_definitions("_CRT_SECURE_NO_WARNINGS=" _WINSOCK_DEPRECATED_NO_WARNINGS)
	add_compile_options(/W3 /wd5287)
endif()

if(DR_ASAN)
	if(MSVC)
		add_compile_options(/fsanitize=address)
		# not with AddressSanitizer: the runtime checks and incremental linking
		foreach(cfg DEBUG RELWITHDEBINFO)
			string(REPLACE "/RTC1" "" CMAKE_C_FLAGS_${cfg} "${CMAKE_C_FLAGS_${cfg}}")
			string(REGEX REPLACE "/INCREMENTAL( |$)" "/INCREMENTAL:NO\\1" CMAKE_EXE_LINKER_FLAGS_${cfg} "${CMAKE_EXE_LINKER_FLAGS_${cfg}}")
		endforeach()
	else()
		add_compile_options(-fsanitize=address -fno-omit-frame-pointer)
		add_link_options(-fsanitize=address)
	endif()
endif()

# --- ENet (vendored, network play): built as it comes, without -Werror -------
file(GLOB ENET_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/enet/*.c")
add_library(enet STATIC ${ENET_SOURCES})
target_include_directories(enet PUBLIC "${CMAKE_SOURCE_DIR}/enet/include")
if(WIN32)
	target_link_libraries(enet PUBLIC ws2_32 winmm)
else()
	# what ENet's configure script would detect on any current Linux/BSD
	target_compile_definitions(enet PRIVATE HAS_SOCKLEN_T HAS_POLL HAS_FCNTL HAS_GETADDRINFO
		HAS_GETNAMEINFO HAS_INET_PTON HAS_INET_NTOP HAS_MSGHDR_FLAGS)
endif()

# --- the game -----------------------------------------------------------------
# every .c in src/ (a new file is picked up on the next build)
file(GLOB DRALLY_SOURCES CONFIGURE_DEPENDS "${CMAKE_SOURCE_DIR}/src/*.c")
add_executable(dRally ${DRALLY_SOURCES})
target_link_libraries(dRally PRIVATE SDL3::SDL3 enet)
target_compile_definitions(dRally PRIVATE
	$<$<BOOL:${DR_MULTIPLAYER}>:DR_MULTIPLAYER>
	$<$<BOOL:${DR_CDCHECK}>:DR_CDCHECK>)

# drally / drally-debug / drally-asan, all in DR_GAME_DIR
if(DR_ASAN)
	set_target_properties(dRally PROPERTIES OUTPUT_NAME "drally-asan" OUTPUT_NAME_DEBUG "drally-asan")
else()
	set_target_properties(dRally PROPERTIES OUTPUT_NAME "drally" OUTPUT_NAME_DEBUG "drally-debug")
endif()
set_target_properties(dRally PROPERTIES RUNTIME_OUTPUT_DIRECTORY "$<1:${DR_GAME_DIR}>")

if(WIN32)

	# SDL3.dll (and with ASan its runtime) next to the exe
	add_custom_command(TARGET dRally POST_BUILD
		COMMAND "${CMAKE_COMMAND}" -E copy_if_different $<TARGET_RUNTIME_DLLS:dRally> "$<TARGET_FILE_DIR:dRally>"
		COMMAND_EXPAND_LISTS)
	if(DR_ASAN AND MSVC)
		get_filename_component(cl_dir "${CMAKE_C_COMPILER}" DIRECTORY)
		foreach(dll clang_rt.asan_dbg_dynamic-x86_64.dll clang_rt.asan_dynamic-x86_64.dll)
			if(EXISTS "${cl_dir}/${dll}")
				add_custom_command(TARGET dRally POST_BUILD
					COMMAND "${CMAKE_COMMAND}" -E copy_if_different "${cl_dir}/${dll}" "$<TARGET_FILE_DIR:dRally>")
			endif()
		endforeach()
	endif()
else()
	find_package(Threads REQUIRED)
	target_link_libraries(dRally PRIVATE m Threads::Threads)
	# libSDL3.so.0 is looked for next to the executable first ($ORIGIN), and
	# copied there like SDL3.dll on Windows: the game folder then runs on a
	# machine without SDL3 (one whose C library is as new as the build's)
	set_target_properties(dRally PROPERTIES BUILD_RPATH "$ORIGIN")
	if(TARGET SDL3::SDL3-shared)
		add_custom_command(TARGET dRally POST_BUILD
			COMMAND "${CMAKE_COMMAND}" -E copy_if_different $<TARGET_FILE:SDL3::SDL3-shared> "$<TARGET_FILE_DIR:dRally>/libSDL3.so.0")
	endif()
	# warnings are errors in the game's own code (not in ENet)
	target_compile_options(dRally PRIVATE -Werror -Wno-unused-result)
endif()

# --- the standalone relay (relay/drrelay.c + the game's net_relay.c) ------------
# Built into the game folder too (relay/ stays source only; it also has its own
# Makefile and build.cmd, which need no SDL3: for a server).
if(DR_RELAY AND NOT DR_ASAN)
	add_executable(drrelay "${CMAKE_SOURCE_DIR}/relay/drrelay.c" "${CMAKE_SOURCE_DIR}/src/net_relay.c")
	target_link_libraries(drrelay PRIVATE enet)
	set_target_properties(drrelay PROPERTIES
		OUTPUT_NAME_DEBUG "drrelay-debug"
		RUNTIME_OUTPUT_DIRECTORY "$<1:${DR_GAME_DIR}>")
endif()
