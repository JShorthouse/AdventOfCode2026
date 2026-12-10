#include <algorithm>
#include <format>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_set>
#include <vector>

enum InstructionType {
    Append,
    Multiply,
    Divide,
    Replace,
    Octal,
    Backspace,
};

struct Instruction {
    InstructionType type;
    char arg1;
    char arg2;
};

std::string decimalToOctal(std::string input) {
    int number = std::stoi(input);
    int octalBuffer[100];
    int i = 0;

    while (number > 0) {
        octalBuffer[i++] = number % 8;
        number /= 8;
    }

    std::string output;
    for (i -= 1; i >= 0; i--) {
        output.push_back('0' + octalBuffer[i]);
    }

    if (output.size() == 0) {
        return "0";
    }

    return output;
}

std::string processInstruction(const std::string& input, const Instruction& instruction) {
    std::string output = input;
    int number;

    switch (instruction.type) {
        case Append:
            if (output == "0") {
                output = instruction.arg1;
            } else {
                output.push_back(instruction.arg1);
            }
            break;
        case Backspace:
            if (output.size() <= 1) {
                output = "0";
            } else {
                output.pop_back();
            }
            break;
        case Replace:
            std::replace(output.begin(), output.end(), instruction.arg1, instruction.arg2);
            break;
        case Multiply:
            number = std::stoi(output);
            number *= (instruction.arg1 - '0');
            output = std::to_string(number);
            break;
        case Divide:
            number = std::stoi(output);
            number /= (instruction.arg1 - '0');
            output = std::to_string(number);
            break;
        case Octal:
            output = decimalToOctal(output);
            break;
        default:
            std::cout << "Invalid instruction" << std::endl;
    }

    if (output.length() > 4) {
        return input;
    } else {
        return output;
    }
}

std::string instructionToString(Instruction instruction) {
    switch (instruction.type) {
        case Append:
            return std::format("[{}]", instruction.arg1);
        case Backspace:
            return "[bksp]";
        case Replace:
            return std::format("[{}->{}]", instruction.arg1, instruction.arg2);
        case Multiply:
            return std::format("[*{}]", instruction.arg1);
        case Divide:
            return std::format("[/{}]", instruction.arg1);
        case Octal:
            return "[oct]";
        default:
            std::cout << "Invalid instruction" << std::endl;
    }
}

int main() {
    std::ifstream input("input/05.txt");
    if (!input.is_open()) {
        throw std::invalid_argument("Failed to open file");
    }

    // Parse input into list by manually splitting on brackets
    std::vector<std::string> input_strings;
    std::string cur_string;
    char ch;
    while (input.get(ch)) {
        if (ch == '[') {
            continue;
        }
        if (ch == ']') {
            if (cur_string.length() > 0) {
                input_strings.push_back(cur_string);
                cur_string.clear();
            }
            continue;
        } else if (ch != '\n' && ch != ' ') {
            cur_string.push_back(ch);
        }
    }

    std::vector<Instruction> instructions;

    for (auto ins_str : input_strings) {
        if (ins_str == "bksp") {
            instructions.push_back({.type = Backspace});
        } else if (ins_str == "oct") {
            instructions.push_back({.type = Octal});
        } else if (ins_str.length() == 1 && ins_str[0] >= '0' && ins_str[0] <= '9') {
            instructions.push_back({.type = Append, .arg1 = ins_str[0]});
        } else if (ins_str[0] == '*') {
            instructions.push_back({.type = Multiply, .arg1 = ins_str[1]});
        } else if (ins_str[0] == '/') {
            instructions.push_back({.type = Divide, .arg1 = ins_str[1]});
        } else if (ins_str.length() == 4 && ins_str[1] == '-' && ins_str[2] == '>') {
            instructions.push_back({.type = Replace, .arg1 = ins_str[0], .arg2 = ins_str[3]});
        } else {
            throw std::invalid_argument("Unrecognised instruction: " + ins_str);
        }
    }

    for (auto instruction : instructions) {
        std::cout << instructionToString(instruction);
    }
    std::cout << std::endl;

    std::unordered_set<int> unique_results;

    for (size_t i = 0; i < instructions.size(); i++) {
        for (size_t j = 0; j < instructions.size(); j++) {
            for (size_t k = 0; k < instructions.size(); k++) {
                std::string output = "0";
                output = processInstruction(output, instructions[i]);
                output = processInstruction(output, instructions[j]);
                output = processInstruction(output, instructions[k]);
                std::cout << output << ": " << instructionToString(instructions[i])
                          << instructionToString(instructions[j]) << instructionToString(instructions[k]) << std::endl;

                unique_results.insert(std::stoi(output));
            }
        }
    }

    for (size_t i = 0; i < instructions.size(); i++) {
        for (size_t j = 0; j < instructions.size(); j++) {
            std::string output = "0";
            output = processInstruction(output, instructions[i]);
            output = processInstruction(output, instructions[j]);
            std::cout << output << ": " << instructionToString(instructions[i]) << instructionToString(instructions[j])
                      << std::endl;

            unique_results.insert(std::stoi(output));
        }
    }

    for (size_t i = 0; i < instructions.size(); i++) {
        std::string output = "0";
        output = processInstruction(output, instructions[i]);
        std::cout << output << ": " << instructionToString(instructions[i]) << std::endl;
        unique_results.insert(std::stoi(output));
    }

    int sum = 0;

    for (auto result : unique_results) {
        sum += result;
    }

    std::cout << "Total: " << sum << std::endl;
}