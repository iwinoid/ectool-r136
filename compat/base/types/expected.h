#ifndef ECCOMPAT_BASE_EXPECTED_H_
#define ECCOMPAT_BASE_EXPECTED_H_
#include <expected>
#include <string>
#include <type_traits>
#include <utility>
namespace base {
template <typename T, typename E>
using expected = std::expected<T, E>;
inline auto unexpected(std::string value) { return std::unexpected<std::string>(std::move(value)); }
template <typename T>
auto ok(T&& value) { return std::expected<std::remove_cvref_t<T>, std::string>(std::forward<T>(value)); }
}
#endif
