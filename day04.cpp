#include <fstream>
#include <iostream>
#include <numeric>
#include <stdexcept>
#include <vector>

int calculate_total_instructions(const std::vector<std::vector<char>>& input_lines) {
    std::vector<int> instruction_lengths;

    for (auto line : input_lines) {
        const int line_length = line.size();

        // Test each line with a sliding window of various sizes, from 1 up to half the total length
        // Start each window off with '?' characters, when a real character is encountered populate that slot
        // The window is valid if the only characters that slot encounters are that character or '?' characters

        int valid_window_size = 0;

        for (int window_size = 1; window_size <= line_length; window_size++) {
            std::vector<char> window = std::vector<char>(window_size, '?');
            bool window_valid = true;

            for (int offset = 0; offset < line_length; offset += window_size) {
                for (int i = 0; i < window.size() && offset + i < line_length; i++) {
                    // std::cout << "Window size: " << window_size << " Offset: " << offset << std::endl;
                    // for (auto window_char : window) {
                    //     std::cout << window_char << ", ";
                    // }
                    // std::cout << std::endl;

                    if (line[offset + i] == '?') continue;
                    if (window[i] == '?') {
                        // std::cout << "HERE";
                        window[i] = line[offset + i];
                        continue;
                    }
                    if (line[offset + i] == window[i]) continue;

                    // The window and line both have different characters, this window size is not valid
                    window_valid = false;
                    goto window_loop_final;
                }
            }
        window_loop_final:

            if (window_valid) {
                valid_window_size = window_size;
                break;
            }
        }

        if (valid_window_size == 0) {
            // Could not find any valid window, only "window" would be the entire length
            valid_window_size = line_length;
        }

        instruction_lengths.push_back(valid_window_size);

        // for (auto ch : line) {
        //     std::cout << ch << ",";
        // }
        // std::cout << ": " << valid_window_size;
        // std::cout << "\n";
    }

    return std::reduce(instruction_lengths.begin(), instruction_lengths.end());
}

int main() {
    std::ifstream input("input/04.txt");
    if (!input.is_open()) {
        throw std::invalid_argument("Failed to open file");
    }

    std::vector<std::vector<char>> input_lines;

    std::vector<char> cur_line;

    char ch;
    while (input.get(ch)) {
        if (ch == '\n') {
            input_lines.push_back(cur_line);
            cur_line.clear();
        } else {
            cur_line.push_back(ch);
        }
    }

    // Push last line
    if (cur_line.size() > 0) input_lines.push_back(cur_line);

    // for(auto line : input_lines) {
    //     for(auto ch : line) {
    //         std::cout << ch << ", ";
    //     }
    //     std::cout << "\n";
    // }

    std::cout << "Total instruction size: " << calculate_total_instructions(input_lines) << std::endl;

    std::vector<char> combined_list;
    for (auto line : input_lines) {
        for (auto ch : line) {
            combined_list.push_back(ch);
        }
    }

    std::cout << "Total instruction size for combined input: " << calculate_total_instructions({combined_list})
              << std::endl;
}