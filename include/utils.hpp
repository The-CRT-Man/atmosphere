#pragma once

#include <string>
#include <vector>

namespace utils {
    template <typename T>
    T parse(std::string_view text) {
        T value;
        auto [ptr, ec] = std::from_chars(text.data(), text.data() + text.size(), value);

        if (ec != std::errc{} || ptr != text.data() + text.size())
            throw std::runtime_error("Invalid float conversion");

        return value;
    }

    void split_line(std::vector<std::string_view>& split_line, std::string_view line, const char* split_char);
}