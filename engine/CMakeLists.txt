add_library(wbat_engine STATIC
	src/engine.cpp
)

target_include_directories(wbat_engine
	PUBLIC
	include
)

target_compile_features(wbat_engine
	PUBLIC
	cxx_std_17
)
