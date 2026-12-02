#ifndef ECCOMPAT_BASE_LOGGING_H_
#define ECCOMPAT_BASE_LOGGING_H_
#include <cstdlib>
#include <iostream>
#include "base/types/to_underlying.h"
#define LOG(sev) std::cerr
#define PLOG(sev) std::cerr
#define DLOG(sev) std::cerr
#define VLOG(level) std::cerr
#define DVLOG(level) std::cerr
#define LOG_IF(sev, cond) if (!(cond)) {} else std::cerr
#define PLOG_IF(sev, cond) if (!(cond)) {} else std::cerr
#define VLOG_IF(level, cond) if (!(cond)) {} else std::cerr
#define CHECK(cond) do { if (!(cond)) { std::cerr << "CHECK failed: " #cond << std::endl; std::abort(); } } while (0)
#define DCHECK(cond) CHECK(cond)
#define CHECK_OP(op, a, b) do { if (!((a) op (b))) { std::cerr << "CHECK failed: " << (a) << " " #op " " << (b) << std::endl; std::abort(); } } while (0)
#define CHECK_EQ(a,b) CHECK_OP(==,a,b)
#define CHECK_NE(a,b) CHECK_OP(!=,a,b)
#define CHECK_LT(a,b) CHECK_OP(<,a,b)
#define CHECK_LE(a,b) CHECK_OP(<=,a,b)
#define CHECK_GT(a,b) CHECK_OP(>,a,b)
#define CHECK_GE(a,b) CHECK_OP(>=,a,b)
#endif
