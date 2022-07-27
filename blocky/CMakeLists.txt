add_executable(blocky)
target_compile_options(blocky PRIVATE ${BLOCKY_C_FLAGS})

target_sources(blocky
  PUBLIC
    args.hh
    common.hh
    embed.cc
    extract.cc
    main.cc
)
target_link_libraries(blocky
  PUBLIC
    args
    liblocky
    minimp4
    openh264
)
