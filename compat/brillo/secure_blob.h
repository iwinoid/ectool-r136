#ifndef ECCOMPAT_BRILLO_SECURE_BLOB_H_
#define ECCOMPAT_BRILLO_SECURE_BLOB_H_
#include <cstdint>
#include <vector>
namespace brillo {
using SecureBlob = std::vector<uint8_t>;
}
#endif
