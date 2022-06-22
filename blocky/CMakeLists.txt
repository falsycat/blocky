add_executable(blocky)
target_compile_options(blocky PRIVATE ${BLOCKY_C_FLAGS})

target_sources(blocky
  PUBLIC
    main.cc
)
target_link_libraries(blocky
  PUBLIC
    liblocky
)
