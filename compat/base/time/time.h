#ifndef ECCOMPAT_BASE_TIME_H_
#define ECCOMPAT_BASE_TIME_H_
#include <chrono>
#include <cmath>
namespace base {
using TimeDelta = std::chrono::milliseconds;
inline constexpr TimeDelta Milliseconds(long long count) { return TimeDelta(count); }
inline constexpr TimeDelta Seconds(long long count) { return std::chrono::duration_cast<TimeDelta>(std::chrono::seconds(count)); }
}
#endif
