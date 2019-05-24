
set(WAKELOCKS_ENABLED_STR "")
if(WAKELOCKS_ENABLED)
  set(WAKELOCKS_ENABLED_STR "#define WAKELOCKS_ENABLED 1")
endif()

configure_file("wakelock.h.template" "adk/wakelock.h" )

install(
  DIRECTORY ${CMAKE_CURRENT_BINARY_DIR}/adk
  DESTINATION ${CMAKE_INSTALL_INCLUDEDIR}
)
