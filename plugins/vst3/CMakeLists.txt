project(PassThrough
	VERSION 0.1.0
	DESCRIPTION "Transparent audio pass-through VST3 plugin"
)
set(target PassThrough)

set(passthrough_sources
	src/processor.cpp
	src/controller.cpp
	src/entry.cpp
)

smtg_add_vst3plugin(${target}
	SOURCES_LIST
	${passthrough_sources}
)

target_include_directories(${target}
	PRIVATE
	include
)

target_compile_features(${target} PUBLIC cxx_std_17)

target_link_libraries(${target}
	PRIVATE
	sdk
	wbat_engine
)

smtg_target_configure_version_file(${target})


