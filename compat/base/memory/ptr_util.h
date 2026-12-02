#ifndef ECCOMPAT_BASE_PTR_UTIL_H_
#define ECCOMPAT_BASE_PTR_UTIL_H_
#include <memory>
namespace base {
template <typename T>
std::unique_ptr<T> WrapUnique(T* ptr) { return std::unique_ptr<T>(ptr); }
}
#endif
