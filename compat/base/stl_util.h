#ifndef ECCOMPAT_BASE_STL_UTIL_H_
#define ECCOMPAT_BASE_STL_UTIL_H_
#include <algorithm>
#include "base/types/to_underlying.h"
namespace base {
template <typename Collection, typename Value>
bool Contains(const Collection& collection, const Value& value) {
  return std::find(collection.begin(), collection.end(), value) != collection.end();
}
template <typename Collection, typename Value>
void Erase(Collection& collection, const Value& value) {
  collection.erase(std::remove(collection.begin(), collection.end(), value), collection.end());
}
}
#endif
