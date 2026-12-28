#include "utils.hpp"

void utils::split_line(std::vector<std::string_view>& split_line, std::string_view line, const char* split_char) {
    split_line.clear();
    std::size_t begin_ptr = 0;
    std::size_t end_ptr = 0;

    for (char c: line) {
        if (c == *split_char) {
            split_line.push_back(line.substr(begin_ptr, end_ptr - begin_ptr));
            begin_ptr = end_ptr + 1;
        }
        end_ptr++;
    }

    split_line.push_back(line.substr(begin_ptr, line.length() - begin_ptr));
}