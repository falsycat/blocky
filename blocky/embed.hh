#pragma once

#include <cassert>
#include <cstring>
#include <optional>

#include "video_decoder.hh"
#include "video_encoder.hh"


namespace blky {

void Embed(const std::vector<uint32_t>& features,
           const std::string& dst_path,
           const std::string& video_path,
           const std::tuple<uint32_t, uint32_t>& div,
           uint32_t                              utime) {
  assert(features.size());

  const uint32_t div_x = std::get<0>(div);
  const uint32_t div_y = std::get<1>(div);

  VideoDecoder dec {video_path};
  std::optional<VideoEncoder> enc;

  std::vector<uint8_t> Y;
  std::vector<uint8_t> U;
  std::vector<uint8_t> V;

  uint32_t last_feat = UINT32_MAX;
  std::vector<uint8_t> feat_pix;
  for (uint32_t time = 0; dec.Decode();) {
    const auto& src = dec.frame();
    if (src.iBufferStatus != 1) continue;
    ++time;

    const uint32_t w = static_cast<uint32_t>(src.UsrData.sSystemBuffer.iWidth);
    const uint32_t h = static_cast<uint32_t>(src.UsrData.sSystemBuffer.iHeight);

    const uint32_t stride_y  = static_cast<uint32_t>(src.UsrData.sSystemBuffer.iStride[0]);
    const uint32_t stride_uv = static_cast<uint32_t>(src.UsrData.sSystemBuffer.iStride[1]);

    const uint8_t* const* srcp = src.pDst;

    // copy buffer to modify
    Y.resize(w*h);
    U.resize(w*h/2/2);
    V.resize(w*h/2/2);
    for (uint32_t y = 0; y < h; ++y) {
      std::memcpy(Y.data()+y*w, srcp[0]+stride_y*y, w);
    }
    for (uint32_t y = 0; y < h/2; ++y) {
      std::memcpy(U.data()+y*(w/2), srcp[1]+stride_uv*y, w/2);
      std::memcpy(V.data()+y*(w/2), srcp[2]+stride_uv*y, w/2);
    }

    // embed a feature to the buffer
    const uint32_t feat = features[(time/utime)%features.size()];

    const uint32_t feat_x = feat%div_x;
    const uint32_t feat_y = feat/div_x;

    const uint32_t feat_size_x = w/div_x;
    const uint32_t feat_size_y = h/div_y;

    const uint32_t feat_offset_x = feat_x*feat_size_x;
    const uint32_t feat_offset_y = feat_y*feat_size_y;

    if (feat != last_feat) {
      feat_pix.resize(feat_size_x*feat_size_y);
      for (uint32_t y = 0; y < feat_size_y; ++y) {
        const uint32_t ay = y+feat_offset_y;
        std::memcpy(feat_pix.data()+y*feat_size_x, Y.data()+ay*w+feat_offset_x, feat_size_x);
        //std::memcpy(feat_pix.data()+(y/2)*(feat_size_x/2), U.data()+(ay/2)*(w/2)+feat_offset_x/2, feat_size_x/2);
        //std::memcpy(feat_pix.data()+(y/2)*(feat_size_x/2)+feat_pix.size()/2, V.data()+(ay/2)*(w/2)+feat_offset_x/2, feat_size_x/2);
      }
      last_feat = feat;
      if (enc) enc->ForceIntraFrame();
    }
    for (uint32_t y = 0; y < feat_size_y; ++y) {
      const uint32_t ay = y+feat_offset_y;
      std::memcpy(Y.data()+ay*w+feat_offset_x, feat_pix.data()+y*feat_size_x, feat_size_x);
      //std::memcpy(U.data()+(ay/2)*(w/2)+feat_offset_x/2, feat_pix.data()+(y/2)*(feat_size_x/2), feat_size_x/2);
      //std::memcpy(V.data()+(ay/2)*(w/2)+feat_offset_x/2, feat_pix.data()+(y/2)*(feat_size_x/2)+feat_pix.size()/2, feat_size_x/2);
    }

    // create an encoder if not yet
    if (!enc) {
      SEncParamBase param = {};
      param.iUsageType     = CAMERA_VIDEO_REAL_TIME;
      param.iPicWidth      = static_cast<int>(w);
      param.iPicHeight     = static_cast<int>(h);
      param.fMaxFrameRate  = 30;
      param.iTargetBitrate = 5000000;
      enc.emplace(dst_path, param);
    }

    // encode
    SSourcePicture dst = {};
    dst.iColorFormat = videoFormatI420;
    dst.pData[0]     = Y.data();
    dst.pData[1]     = U.data();
    dst.pData[2]     = V.data();
    dst.iStride[0]   = static_cast<int>(w);
    dst.iStride[1]   = static_cast<int>(w/2);
    dst.iStride[2]   = static_cast<int>(w/2);
    dst.iPicWidth    = static_cast<int>(w);
    dst.iPicHeight   = static_cast<int>(h);
    dst.uiTimeStamp  = static_cast<int64_t>(src.uiOutYuvTimeStamp);
    enc->Encode(dst);
  }
}

}  // namespace blky
