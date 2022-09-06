set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${BLKY_CXX_FLAGS} -I ${PROJECT_SOURCE_DIR}")

add_executable(bidx_video common.hh bidx_video.cc)
target_link_libraries(bidx_video PRIVATE args minimp4 openh264)

add_executable(video_fprob common.hh video_fprob.cc)
target_link_libraries(video_fprob PRIVATE args minimp4 openh264)

add_executable(cprob_code common.hh cprob_code.cc)
target_link_libraries(cprob_code PRIVATE args minimp4 openh264)
