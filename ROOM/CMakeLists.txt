# The following lines of boilerplate have to be in your project's
# CMakeLists in this exact order for cmake to work correctly
cmake_minimum_required(VERSION 3.5)

set(
	ENV{IDF_COMPONENT_MANAGER}
	"1"
)
set(
	EXTRA_COMPONENT_DIRS
	"${CMAKE_CURRENT_LIST_DIR}/../_ROBO"
	"${CMAKE_CURRENT_LIST_DIR}/../_ROBO/_HOME"
	"${CMAKE_CURRENT_LIST_DIR}/../_ROBO/_HOME/_ROOM"
)
include($ENV{IDF_PATH}/tools/cmake/project.cmake)
idf_build_set_property(COMPILE_OPTIONS "-Wno-format-truncation" APPEND)
idf_build_set_property(COMPILE_OPTIONS "-Wno-error=unused-parameter" APPEND)
idf_build_set_property(LINK_OPTIONS "-Wl,--wrap=esp_panic_handler" APPEND)
project(ROOM)
