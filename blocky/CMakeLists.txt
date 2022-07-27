add_executable(blocky)
target_compile_options(blocky PRIVATE ${BLOCKY_C_FLAGS})

target_sources(blocky
  PUBLIC
    main.cc

    bytes.hh
    common.hh
    embed.hh
    extract.hh
    video_encoder.hh
    video_decoder.hh
)
target_link_libraries(blocky
  PUBLIC
    args
    liblocky
    minimp4
    openh264
)
