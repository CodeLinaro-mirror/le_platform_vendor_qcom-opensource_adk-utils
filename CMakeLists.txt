cmake_minimum_required(VERSION 3.0)

project(adk-utils)

include(GNUInstallDirs)

option(WAKELOCKS_ENABLED "Enable Wakelocks" ON)

# Add manager projects
add_subdirectory(adk-log)
add_subdirectory(adk-wakelock)

