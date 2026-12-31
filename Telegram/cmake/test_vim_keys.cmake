# This file is part of Telegram Desktop,
# the official desktop application for the Telegram messaging service.
#
# For license and copyright information please follow this link:
# https://github.com/telegramdesktop/tdesktop/blob/master/LEGAL

add_executable(test_vim_keys)
init_non_host_target(test_vim_keys "(tests)")

nice_target_sources(test_vim_keys ${src_loc}
PRIVATE
    tests/test_vim_keys.cpp
    window/window_vim_keys.h
)

target_include_directories(test_vim_keys
PRIVATE
    ${src_loc}
)

target_link_libraries(test_vim_keys
PRIVATE
    desktop-app::lib_base
)

set_target_properties(test_vim_keys PROPERTIES
    EXCLUDE_FROM_ALL TRUE
    EXCLUDE_FROM_DEFAULT_BUILD TRUE
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/test_vim_keys
)
