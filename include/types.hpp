#pragma once

#include <string>
#include <tuple>

namespace stdx::details {

// Класс для хранения ошибки неуспешного сканирования

struct scan_error {
    std::string message;
};

// Шаблонный класс для хранения результатов успешного сканирования

template <typename... Ts>
struct scan_result {
    std::tuple<Ts...> data;

    const std::tuple<Ts...>& values() const {
        return data;
    }

    std::tuple<Ts...>& values() {
        return data;
    }
};

template <typename T>
using scan_value_t = std::remove_cv_t<T>;

template <typename T>
constexpr bool is_supported_scan_type_v = std::is_same_v<scan_value_t<T>, int8_t> ||
    std::is_same_v<scan_value_t<T>, int16_t> ||
    std::is_same_v<scan_value_t<T>, int32_t> ||
    std::is_same_v<scan_value_t<T>, int64_t> ||
    std::is_same_v<scan_value_t<T>, uint8_t> ||
    std::is_same_v<scan_value_t<T>, uint16_t> ||
    std::is_same_v<scan_value_t<T>, uint32_t> ||
    std::is_same_v<scan_value_t<T>, uint64_t> ||
    std::is_same_v<scan_value_t<T>, float> ||
    std::is_same_v<scan_value_t<T>, double> ||
    std::is_same_v<scan_value_t<T>, std::string_view> ||
    std::is_same_v<scan_value_t<T>, std::string>;

} // namespace stdx::details
