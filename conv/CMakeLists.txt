add_executable(fidx_stego common.hh fidx_stego.cc)
target_link_libraries(fidx_stego PRIVATE args minimp4 openh264)

add_executable(stego_fprob common.hh stego_fprob.cc)
target_link_libraries(stego_fprob PRIVATE args minimp4 openh264)

add_executable(fcprob_fcode common.hh fcprob_fcode.cc)
target_link_libraries(fcprob_fcode PRIVATE args)
