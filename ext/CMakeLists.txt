file(ARCHIVE_EXTRACT INPUT "${CMAKE_CURRENT_SOURCE_DIR}/src.zip" DESTINATION "${CMAKE_CURRENT_SOURCE_DIR}")

if(NOT TARGET klib::klib)
  message(STATUS "[klib]")
  add_subdirectory(src/klib)
endif()

if(NOT TARGET djson::djson)
  message(STATUS "[djson]")
  add_subdirectory(src/djson)
endif()

if(LOCC_BUILD_CLI AND NOT TARGET clap::clap)
  message(STATUS "[clap]")
  add_subdirectory(src/clap)
endif()
