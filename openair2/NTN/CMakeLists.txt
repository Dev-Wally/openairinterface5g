add_library(ntn_profile
  ntn_profile.c
)

target_include_directories(ntn_profile PUBLIC
  ${CMAKE_CURRENT_SOURCE_DIR}
)
