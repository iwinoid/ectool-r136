#ifndef ECCOMPAT_BRILLO_ENUM_FLAGS_H_
#define ECCOMPAT_BRILLO_ENUM_FLAGS_H_
#include <cstdint>
#include <type_traits>
#define DECLARE_FLAGS_ENUM(Enum) \
inline constexpr Enum operator|(Enum lhs, Enum rhs) { \
  using U = std::underlying_type_t<Enum>; \
  return static_cast<Enum>(static_cast<U>(lhs) | static_cast<U>(rhs)); \
} \
inline constexpr Enum operator&(Enum lhs, Enum rhs) { \
  using U = std::underlying_type_t<Enum>; \
  return static_cast<Enum>(static_cast<U>(lhs) & static_cast<U>(rhs)); \
} \
inline constexpr Enum operator~(Enum value) { \
  using U = std::underlying_type_t<Enum>; \
  return static_cast<Enum>(~static_cast<U>(value)); \
} \
inline Enum& operator|=(Enum& lhs, Enum rhs) { lhs = lhs | rhs; return lhs; } \
inline Enum& operator&=(Enum& lhs, Enum rhs) { lhs = lhs & rhs; return lhs; }
#endif
