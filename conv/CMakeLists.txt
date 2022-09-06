set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${BLKY_CXX_FLAGS} -I ${PROJECT_SOURCE_DIR}")

add_executable(bidx_video common.hh bidx_video.cc)
target_link_libraries(bidx_video PRIVATE args minimp4 openh264)

add_executable(video_bprob common.hh video_bprob.cc)
target_link_libraries(video_bprob PRIVATE args minimp4 openh264)
