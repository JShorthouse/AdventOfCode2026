#include <algorithm>
#include <fstream>
#include <iostream>
#include <vector>
#include <stdexcept>

void print_grid(std::vector<std::vector<bool>>& grid) {
    for (auto row : grid) {
        for (auto col : row) {
            std::cout << (col ? "X" : " ");
        }
        std::cout << std::endl;
    }
}

int main() {
    std::ifstream input("input/03.txt");
    if(!input.is_open()) {
        throw std::invalid_argument("Failed to open file");
    }

    std::vector<std::vector<bool>> grid;

    std::vector<bool> cur_line;

    char ch;
    while (input.get(ch)) {
        if (ch == '\n') {
            grid.push_back(cur_line);
            cur_line.clear();
        } else {
            cur_line.push_back(ch == '#');
        }
    }

    // Push last line
    if (cur_line.size() > 0) grid.push_back(cur_line);

    int square_count = 0;

    // Iterate over top left squares
    for (int y = 0; y < grid.size() - 1; y++) {
        for (int x = 0; x < grid[0].size() - 1; x++) {
            if (grid[y][x]) {
                // For square, iterate on all potential squares
                int max_y = grid.size() - 1 - y;
                int max_x = grid[0].size() - 1 - x;

                int max_length = std::min(max_y, max_x);

                for (int length = 1; length <= max_length; length++) {
                    if (grid[y][x + length] && grid[y + length][x + length] &&
                        grid[y + length][x]) {
                        square_count += 1;
                    }
                }
            }
        }
    }

    print_grid(grid);

    std::cout << "Total squares: " << square_count << std::endl;
}