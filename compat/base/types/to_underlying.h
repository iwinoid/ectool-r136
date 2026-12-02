#ifndef ECCOMPAT_BASE_TO_UNDERLYING_H_
#define ECCOMPAT_BASE_TO_UNDERLYING_H_
#include <type_traits>
#include <utility>
namespace base {
template <typename T>
constexpr auto to_underlying(T value) noexcept {
  return std::to_underlying(value);
}
}
#endif
