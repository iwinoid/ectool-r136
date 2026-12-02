#ifndef ECCOMPAT_BASE_EINTR_WRAPPER_H_
#define ECCOMPAT_BASE_EINTR_WRAPPER_H_
#include <cerrno>
#include <utility>
namespace base {
template <typename Function>
auto HANDLE_EINTR(Function function) -> decltype(function()) {
  decltype(function()) result;
  do { result = function(); } while (result == -1 && errno == EINTR);
  return result;
}
}
#define HANDLE_EINTR(expr) ::base::HANDLE_EINTR([&]() { return (expr); })
#endif
