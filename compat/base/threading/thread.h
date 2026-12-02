#ifndef ECCOMPAT_BASE_THREADING_THREAD_H_
#define ECCOMPAT_BASE_THREADING_THREAD_H_
#include "base/threading/platform_thread.h"
namespace base {
class Thread {
 public:
  Thread() = default;
  virtual ~Thread() = default;
};
}
#endif
