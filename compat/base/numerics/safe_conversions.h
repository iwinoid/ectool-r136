#ifndef ECCOMPAT_BASE_SAFE_CONVERSIONS_H_
#define ECCOMPAT_BASE_SAFE_CONVERSIONS_H_
#include <type_traits>
namespace base {
template <typename T, typename U>
constexpr T checked_cast(U value) { return static_cast<T>(value); }
}
#endif
