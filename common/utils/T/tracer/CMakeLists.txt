add_library(tracer_utils OBJECT configuration.c database.c event.c handler.c utils.c)
target_link_libraries(tracer_utils PUBLIC m pthread)

add_executable(record record.c)
target_link_libraries(record PRIVATE tracer_utils)

add_executable(replay replay.c)
target_link_libraries(replay PRIVATE tracer_utils)

add_executable(extract_config extract_config.c)
target_link_libraries(extract_config PRIVATE tracer_utils)

add_executable(extract_input_subframe extract_input_subframe.c)
target_link_libraries(extract_input_subframe PRIVATE tracer_utils)

add_executable(extract_output_subframe extract_output_subframe.c)
target_link_libraries(extract_output_subframe PRIVATE tracer_utils)

add_executable(extract extract.c)
target_link_libraries(extract PRIVATE tracer_utils)

add_executable(macpdu2wireshark macpdu2wireshark.c)
target_link_libraries(macpdu2wireshark PRIVATE tracer_utils)

add_executable(multi multi.c)
target_link_libraries(multi PRIVATE tracer_utils T)
target_include_directories(multi PRIVATE ..)

add_executable(textlog textlog.c)
target_link_libraries(textlog PRIVATE tracer_utils tracer_filter
                      tracer_logger tracer_view)

include(FetchContent)

find_library(CLICKHOUSE_CPP clickhouse-cpp-lib)

if(NOT CLICKHOUSE_CPP)
  # Save current BUILD_SHARED_LIBS setting
  set(SAVED_BUILD_SHARED_LIBS ${BUILD_SHARED_LIBS})

  # Configure options for clickhouse-cpp
  set(BUILD_SHARED_LIBS ON CACHE BOOL "" FORCE)

  # Save current compiler flags and disable -Werror for clickhouse-cpp
  set(SAVED_CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
  set(SAVED_CMAKE_C_FLAGS "${CMAKE_C_FLAGS}")

  # Remove -Werror and similar flags
  string(REPLACE "-Werror" "" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
  string(REPLACE "-Werror" "" CMAKE_C_FLAGS "${CMAKE_C_FLAGS}")
  string(REPLACE "-Wall" "-w" CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS}")
  string(REPLACE "-Wall" "-w" CMAKE_C_FLAGS "${CMAKE_C_FLAGS}")

  FetchContent_Declare(clickhouse-cpp
    GIT_REPOSITORY https://github.com/ClickHouse/clickhouse-cpp.git
    GIT_TAG        master
  )

  FetchContent_MakeAvailable(clickhouse-cpp)

  # Restore original compiler flags and BUILD_SHARED_LIBS
  set(CMAKE_CXX_FLAGS "${SAVED_CMAKE_CXX_FLAGS}")
  set(CMAKE_C_FLAGS "${SAVED_CMAKE_C_FLAGS}")
  set(BUILD_SHARED_LIBS ${SAVED_BUILD_SHARED_LIBS} CACHE BOOL "" FORCE)

  if(TARGET clickhouse-cpp-lib)
    set(CLICKHOUSE_CPP clickhouse-cpp-lib)
    message(STATUS "ClickHouse C++ library fetched and configured")
  endif()
endif()

add_subdirectory(filter)
add_subdirectory(logger)
add_subdirectory(view)

set(FETCHCONTENT_QUIET FALSE)
FetchContent_Declare(fmtlog
  GIT_REPOSITORY https://github.com/MengRao/fmtlog
  GIT_TAG        main
  GIT_SHALLOW FALSE
)
FetchContent_MakeAvailable(fmtlog)

# Create fmtlog library target if not already created
if(NOT TARGET fmtlog-shared AND DEFINED fmtlog_SOURCE_DIR)
  # Save and set BUILD_SHARED_LIBS for fmt
  set(SAVED_BUILD_SHARED_LIBS_FMT ${BUILD_SHARED_LIBS})

  # First, build fmt library (fmtlog's dependency) as shared
  set(FMT_INSTALL OFF CACHE BOOL "" FORCE)
  set(FMT_HEADER_ONLY OFF CACHE BOOL "" FORCE)
  set(FMT_TEST OFF CACHE BOOL "" FORCE)
  set(BUILD_SHARED_LIBS ON CACHE BOOL "" FORCE)
  add_subdirectory(${fmtlog_SOURCE_DIR}/fmt ${CMAKE_CURRENT_BINARY_DIR}/fmt-build EXCLUDE_FROM_ALL)

  # Restore BUILD_SHARED_LIBS after fmt
  set(BUILD_SHARED_LIBS ${SAVED_BUILD_SHARED_LIBS_FMT} CACHE BOOL "" FORCE)

  # Build fmtlog as a shared library
  add_library(fmtlog-shared SHARED ${fmtlog_SOURCE_DIR}/fmtlog.cc)
  target_include_directories(fmtlog-shared PUBLIC ${fmtlog_SOURCE_DIR})
  target_link_libraries(fmtlog-shared PUBLIC pthread fmt)
  # Create alias for consistency
  add_library(fmtlog::fmtlog ALIAS fmtlog-shared)
endif()

# Now build record_db with fmtlog support
if(CLICKHOUSE_CPP OR TARGET clickhouse-cpp-lib)
  add_executable(record_db record_db.cpp)

  if(TARGET clickhouse-cpp-lib)
    if(TARGET fmtlog-shared)
      target_include_directories(record_db PRIVATE ${fmtlog_SOURCE_DIR} ${fmtlog_SOURCE_DIR}/fmt/include)
      target_link_libraries(record_db PRIVATE tracer_utils clickhouse-cpp-lib fmtlog-shared fmt)
      message(STATUS "Building record_db with ClickHouse and fmtlog support (shared libraries)")
    endif()
  else()
    if(TARGET fmtlog-shared)
      target_include_directories(record_db PRIVATE ${fmtlog_SOURCE_DIR} ${fmtlog_SOURCE_DIR}/fmt/include)
      target_link_libraries(record_db PRIVATE tracer_utils ${CLICKHOUSE_CPP} fmtlog-shared fmt)
      message(STATUS "Building record_db with ClickHouse and fmtlog support (shared libraries)")
    endif()
  endif()

  target_compile_options(record_db PRIVATE -Wno-error)
  target_compile_features(record_db PRIVATE cxx_std_11)
else()
  message(STATUS "ClickHouse C++ library not found - skipping record_db")
  message(STATUS "  To enable: install from https://github.com/ClickHouse/clickhouse-cpp")
endif()

add_custom_target(T_tools)
add_dependencies(T_tools
                 record replay extract_config extract_input_subframe
                 extract_output_subframe extract macpdu2wireshark multi
                 textlog)

# Add record_db to T_tools if it was built
if(TARGET record_db)
  add_dependencies(T_tools record_db)
endif()

add_dependencies(nr-softmodem T_tools)
add_dependencies(nr-uesoftmodem T_tools)
add_dependencies(lte-softmodem T_tools)
add_dependencies(lte-uesoftmodem T_tools)

# Some T tracer tools need additional libraries (Xft, also PNG) that come with
# a long list of dependencies. We put it behind a separate option for
# GUI-related tools so they can be added on demand, if necessary.
add_boolean_option(T_TRACER_GUI OFF  "Compile T tracer GUI tools" OFF)
if(T_TRACER_GUI)
  add_library(tracer_events OBJECT event_selector.c)

  find_library(png png REQUIRED)
  add_executable(enb enb.c)
  target_link_libraries(enb PRIVATE tracer_utils tracer_filter tracer_gui
                        tracer_logger tracer_view tracer_events)
  target_link_libraries(enb PRIVATE png)

  add_executable(gnb gnb.c)
  target_link_libraries(gnb PRIVATE tracer_utils tracer_filter tracer_gui
                        tracer_logger tracer_view tracer_events)
  target_link_libraries(gnb PRIVATE png)

  add_executable(gnb_mac gnb_mac.c)
  target_link_libraries(gnb_mac PRIVATE tracer_utils tracer_filter tracer_gui
                        tracer_logger tracer_view tracer_events)

  add_executable(ue ue.c)
  target_link_libraries(ue PRIVATE tracer_utils tracer_view tracer_gui
                        tracer_logger tracer_filter tracer_events)
  target_link_libraries(ue PRIVATE png)

  add_executable(vcd vcd.c)
  target_link_libraries(vcd PRIVATE tracer_utils tracer_filter tracer_gui
                        tracer_logger tracer_view tracer_events)

  add_executable(to_vcd to_vcd.c)
  target_link_libraries(to_vcd PRIVATE tracer_utils tracer_filter tracer_gui
                        tracer_logger tracer_view tracer_events)

  add_subdirectory(gui)

  add_dependencies(T_tools enb gnb gnb_mac ue vcd to_vcd)
endif()
