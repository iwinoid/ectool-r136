#ifndef ECCOMPAT_BASE_STRCAT_H_
#define ECCOMPAT_BASE_STRCAT_H_
#include <initializer_list>
#include <string>
namespace base {
inline void StrAppend(std::string* destination, const std::initializer_list<std::string>& pieces) {
  for (const std::string& piece : pieces) destination->append(piece);
}
}
#endif
