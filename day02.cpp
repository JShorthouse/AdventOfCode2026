#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

enum Colour {
    RED,
    ORANGE,
    YELLOW,
    GREEN,
    BLUE,
    VIOLET,
    NUM_COLOURS,
};

int calculateDistances(std::vector<Colour> input) {
    Colour cur_colour = Colour::RED;
    int total_distance = 0;
    for (Colour next_colour : input) {
        if (cur_colour < next_colour) {
            // Within current run, no loop needed
            total_distance += next_colour - cur_colour;
        } else {
            // Add on distance to loop around the end
            total_distance += Colour::NUM_COLOURS - cur_colour;
            // Add on distance from start
            total_distance += next_colour;
        }

        cur_colour = next_colour;
    }
    return total_distance;
}

int main() {
    std::ifstream input("input/02.txt");

    std::vector<Colour> input_list;

    char ch;
    while (input.get(ch)) {
        Colour next_colour;

        switch (ch) {
            case 'r':
                next_colour = Colour::RED;
                break;
            case 'o':
                next_colour = Colour::ORANGE;
                break;
            case 'y':
                next_colour = Colour::YELLOW;
                break;
            case 'g':
                next_colour = Colour::GREEN;
                break;
            case 'b':
                next_colour = Colour::BLUE;
                break;
            case 'v':
                next_colour = Colour::VIOLET;
                break;
            default:
                throw std::invalid_argument(std::string("Invalid input: ") + ch);
        }

        input_list.push_back(next_colour);
    }

    std::cout << "Part 1: " << calculateDistances(input_list) << std::endl;

    // Repeating same colour will add maximum distance
    // When jumping to a different colour the cur_colour - 1 will provide the most distance

    // Therefore just sort as red first, and then the rest of the colours in reverse order
    std::sort(input_list.begin(), input_list.end(),
              [](auto& left, auto& right) {
                  if (left == Colour::RED && right != Colour::RED) return true;
                  if (right == Colour::RED) return false;
                  return left > right;
              });

    for (Colour next_colour : input_list) std::cout << next_colour;
    std::cout << std::endl;

    std::cout << "Part 2: " << calculateDistances(input_list) << std::endl;
}