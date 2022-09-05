set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${BLKY_CXX_FLAGS} -I ${PROJECT_SOURCE_DIR}")

add_executable(video_bprob video_bprob.cc)
target_link_libraries(video_bprob PRIVATE args minimp4 openh264)
