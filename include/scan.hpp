#pragma once

#include <cstdint>
#include <type_traits>

#include "parse.hpp"
#include "types.hpp"

namespace stdx {

// замените болванку функции scan на рабочую версию
template <typename... Ts>
std::expected<details::scan_result<Ts...>, details::scan_error> scan(std::string_view input, std::string_view format) {
    static_assert(
        ((!std::is_reference_v<Ts>) && ...),
        "types not support"
    );
    static_assert(
        ((details::is_supported_scan_type_v<Ts>) && ...),
        "unsupported type"
    );

    auto sources = details::parse_sources<Ts...>(input, format);
    if (!sources) {
        return std::unexpected(sources.error());
    }

    const auto& format_parts = sources->first;
    const auto& input_parts = sources->second;

    if (format_parts.size() != sizeof...(Ts) || input_parts.size() != sizeof...(Ts)) {
        return std::unexpected(details::scan_error{"invalid_count"});
    }

    std::tuple<details::scan_value_t<Ts>...> parsed_values;
    bool has_error = false;
    details::scan_error error;

    [&]<size_t... Indexes>(std::index_sequence<Indexes...>) {
        (
            [&] {
                if (has_error) {
                    return;
                }

                using current_type = std::tuple_element_t<Indexes, std::tuple<Ts...>>;
                auto parsed_value =
                    details::parse_value_with_format<current_type>(input_parts[Indexes], format_parts[Indexes]);

                if (!parsed_value) {
                    has_error = true;
                    error = parsed_value.error();
                    return;
                }

                std::get<Indexes>(parsed_values) = std::move(*parsed_value);
            }(),
            ...
        );
    }(std::index_sequence_for<Ts...>{});

    if (has_error) {
        return std::unexpected(error);
    }

    return [&]<size_t... Indexes>(std::index_sequence<Indexes...>) {
        return details::scan_result<Ts...>{std::tuple<Ts...>{std::get<Indexes>(parsed_values)...}};
    }(std::index_sequence_for<Ts...>{});
}

} // namespace stdx
