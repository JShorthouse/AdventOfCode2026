#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>
#include <map>
#include <string>
#include <utility>
#include <vector>

int main() {
    std::ifstream input("input/01.txt");

    std::vector<int> input_list;
    std::map<int, int> occurences;

    for (std::string line; getline(input, line);) {
        input_list.push_back(std::stoi(line));
    }

    for (auto line : input_list) {
        if (occurences.count(line) == 0) {
            // Insert new value
            occurences[line] = 1;
        } else {
            // Update existing value
            occurences[line] += 1;
        }
    }

    // Convert map to vector of pairs so we can sort it
    std::vector<std::pair<int, int>> sorted_list;
    for (auto pair : occurences) sorted_list.push_back(pair);

    std::sort(sorted_list.begin(), sorted_list.end(),
              [](auto& left, auto& right) { return left.second > right.second; });

    std::cout << "Product of top 3 values: "
              << sorted_list[0].first * sorted_list[1].first * sorted_list[2].first
              << std::endl;

    std::cout << "Product of bottom 3 values: "
              << sorted_list[sorted_list.size() - 1].first * 
			     sorted_list[sorted_list.size() - 2].first * 
				 sorted_list[sorted_list.size() - 3].first
              << std::endl;
}
