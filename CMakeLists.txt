cmake_minimum_required(VERSION 3.25)

project(wbat
	VERSION 0.1.0
	DESCRIPTION "Weebit Linux audio plugin development"
)

set(SMTG_ENABLE_VST3_PLUGIN_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_VST3_HOSTING_EXAMPLES OFF CACHE BOOL "" FORCE)
set(SMTG_ENABLE_VSTGUI_SUPPORT OFF CACHE BOOL "" FORCE)

add_subdirectory(external/vst3sdk)
smtg_enable_vst3_sdk()

add_subdirectory(engine)
add_subdirectory(plugins/vst3)
