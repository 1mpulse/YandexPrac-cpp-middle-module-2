#pragma once

#include <cmath>
#include <cstdlib>
#include <expected>
#include <limits>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

#include "types.hpp"

namespace stdx::details {

template <typename T>
std::expected<T, scan_error> parse_value(std::string_view input) {
    if constexpr (std::is_same_v<T, std::string>) {
        return std::string{input};
    }

    if constexpr (std::is_integral_v<T> && !std::is_same_v<T, bool>) {
        std::string buffer{input};
        const char* begin = buffer.c_str();
        char* end = nullptr;

        if constexpr (std::is_signed_v<T>) {
            long long value = std::strtoll(begin, &end, 10);

            if (begin == end) {
                return std::unexpected(scan_error{"invalid_input int"});
            }

            if (*end != '\0') {
                return std::unexpected(scan_error{"failed_parse int"});
            }

            auto min_value = std::numeric_limits<T>::min();
            auto max_value = std::numeric_limits<T>::max();
            if (value < min_value || value > max_value) {
                return std::unexpected(scan_error{"overflow int"});
            }

            return static_cast<T>(value);
        }

        unsigned long long value = std::strtoull(begin, &end, 10);

        if (begin == end) {
            return std::unexpected(scan_error{"invalid_input int"});
        }

        if (*end != '\0') {
            return std::unexpected(scan_error{"failed_parse int"});
        }

        auto max_value = std::numeric_limits<T>::max();
        if (value > max_value) {
            return std::unexpected(scan_error{"overflow int"});
        }

        return static_cast<T>(value);
    }

    if constexpr (std::is_floating_point_v<T>) {
        std::string buffer{input};
        const char* begin = buffer.c_str();
        char* end = nullptr;

        long double value = std::strtold(begin, &end);

        if (begin == end) {
            return std::unexpected(scan_error{"invalid_input float"});
        }

        if (*end != '\0') {
            return std::unexpected(scan_error{"failed_parse float"});
        }

        if (std::isinf(static_cast<double>(value))) {
            return std::unexpected(scan_error{"overflow float"});
        }

        auto min_value = std::numeric_limits<T>::lowest();
        auto max_value = std::numeric_limits<T>::max();
        if (value < min_value || value > max_value) {
            return std::unexpected(scan_error{"overflow float"});
        }

        return static_cast<T>(value);
    }

    return std::unexpected(scan_error{"unsupported type"});
}

// Функция для парсинга значения с учетом спецификатора формата
template <typename T>
std::expected<T, scan_error> parse_value_with_format(std::string_view input, std::string_view fmt) {
    if constexpr (std::is_same_v<T, std::string>) {
        if (!fmt.empty() && fmt != "s") {
            return std::unexpected(scan_error{"invalid_input string"});
        }

        return parse_value<T>(input);
    }

    if constexpr (std::is_integral_v<T> && !std::is_same_v<T, bool>) {
        if (!fmt.empty() && fmt != "d") {
            return std::unexpected(scan_error{"invalid_input int"});
        }

        return parse_value<T>(input);
    }

    if constexpr (std::is_floating_point_v<T>) {
        if (!fmt.empty() && fmt != "f") {
            return std::unexpected(scan_error{"invalid_input float"});
        }

        return parse_value<T>(input);
    }

    return std::unexpected(scan_error{"unsupported type"});
}

// Функция для проверки корректности входных данных и выделения из обеих строк интересующих данных для парсинга
template <typename... Ts>
std::expected<std::pair<std::vector<std::string_view>, std::vector<std::string_view>>, scan_error>
parse_sources(std::string_view input, std::string_view format) {
    std::vector<std::string_view> format_parts;  // Части формата между {}
    std::vector<std::string_view> input_parts;
    size_t start = 0;
    while (true) {
        size_t open = format.find('{', start);
        if (open == std::string_view::npos) {
            break;
        }
        size_t close = format.find('}', open);
        if (close == std::string_view::npos) {
            break;
        }

        // Если между предыдущей } и текущей { есть текст,
        // проверяем его наличие во входной строке
        if (open > start) {
            std::string_view between = format.substr(start, open - start);
            auto pos = input.find(between);
            if (input.size() < between.size() || pos == std::string_view::npos) {
                return std::unexpected(scan_error{"Unformatted text in input and format string are different"});
            }
            if (start != 0) {
                input_parts.emplace_back(input.substr(0, pos));
            }

            input = input.substr(pos + between.size());
        }

        // Сохраняем спецификатор формата (то, что между {})
        format_parts.push_back(format.substr(open + 1, close - open - 1));
        start = close + 1;
    }

    // Проверяем оставшийся текст после последней }
    if (start < format.size()) {
        std::string_view remaining_format = format.substr(start);
        auto pos = input.find(remaining_format);
        if (input.size() < remaining_format.size() || pos == std::string_view::npos) {
            return std::unexpected(scan_error{"Unformatted text in input and format string are different"});
        }
        input_parts.emplace_back(input.substr(0, pos));
        input = input.substr(pos + remaining_format.size());
    } else {
        input_parts.emplace_back(input);
    }
    return std::pair{format_parts, input_parts};
}

} // namespace stdx::details