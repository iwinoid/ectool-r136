#ifndef ECCOMPAT_BASE_PLATFORM_THREAD_H_
#define ECCOMPAT_BASE_PLATFORM_THREAD_H_
#include <chrono>
#include <thread>
#include "base/time/time.h"
namespace base {
class PlatformThread {
 public:
  static void Sleep(TimeDelta duration) { std::this_thread::sleep_for(duration); }
};
}
#endif
