#pragma once

#include "bos/element.hpp"
#include <vector>

namespace bos {

template <size_t PAYLOAD_BYTES> struct Bucket {
  std::vector<Element<PAYLOAD_BYTES>> e;
};

} // namespace bos
