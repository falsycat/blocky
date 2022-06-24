#pragma once

#include <cstdint>
#include <tuple>
#include <vector>

#include "common.hh"


namespace blky {

std::vector<Feature> BytesEncoder(
    const std::vector<uint8_t>&     bytes,
    std::tuple<uint32_t, uint32_t>& feats_num,
    uint8_t                         feat_bits,
    uint32_t                        first,
    uint64_t                        seed) {
  (void) bytes;
  (void) feats_num;
  (void) feat_bits;
  (void) first;
  (void) seed;
  return {};
}

}  // namespace blky
