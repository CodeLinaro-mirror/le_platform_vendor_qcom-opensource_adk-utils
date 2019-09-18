cmake_minimum_required(VERSION 3.0)

project(adk-utils)

include(GNUInstallDirs)

option(WAKELOCKS_ENABLED "Enable Wakelocks" ON)

#only one of the options below should be selected
option(ADK_LOG_BACKEND_DEFAULT_STDOUT  "Set the default logging to STDOUT" OFF)
option(ADK_LOG_BACKEND_DEFAULT_STDERR  "Set the default logging to STDERR" ON)
option(ADK_LOG_BACKEND_DEFAULT_SYSLOG  "Set the default logging to SYSLOG" OFF)
option(ADK_LOG_BACKEND_DEFAULT_SYSTEMD "Set the default logging to SYSTEMD" OFF)

set(ADK_LOG_LEVEL DEBUG CACHE STRING "Set the default logging")
set_property(CACHE ADK_LOG_LEVEL PROPERTY STRINGS EMERG ALERT CRIT ERROR WARNING NOTICE INFO DEBUG)

# Add manager projects
add_subdirectory(adk-log)
add_subdirectory(adk-wakelock)

