#ifndef ECCOMPAT_BASE_SPAN_H_
#define ECCOMPAT_BASE_SPAN_H_
#include <span>
namespace base {
using std::span;
using std::dynamic_extent;
template <typename T, size_t N>
constexpr span<T> make_span(T (&array)[N]) { return span<T>(array, N); }
}
#endif
