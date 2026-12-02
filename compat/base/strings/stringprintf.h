#ifndef ECCOMPAT_BASE_STRINGPRINTF_H_
#define ECCOMPAT_BASE_STRINGPRINTF_H_
#include <cstdarg>
#include <string>
#include <vector>
namespace base {
inline std::string StringPrintf(const char* format, ...) {
  va_list args;
  va_start(args, format);
  va_list copy;
  va_copy(copy, args);
  int length = std::vsnprintf(nullptr, 0, format, copy);
  va_end(copy);
  std::string result;
  if (length > 0) {
    std::vector<char> buffer(static_cast<size_t>(length) + 1);
    std::vsnprintf(buffer.data(), buffer.size(), format, args);
    result.assign(buffer.data(), static_cast<size_t>(length));
  }
  va_end(args);
  return result;
}
}
#endif
