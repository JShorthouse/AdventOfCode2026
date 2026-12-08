#include <algorithm>
#include <format>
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
    // std::vector<Instruction> instructions = {{type : InstructionType::Append, arg1 : '9'},
    //                                          {type : InstructionType::Multiply, arg1 : '9'},
    //                                          {type : InstructionType::Divide, arg1 : '2'},
    //                                          {type : InstructionType::Replace, arg1 : '1', arg2 : '9'},
    //                                          {type : InstructionType::Octal},
    //                                          {type : InstructionType::Backspace}};

    // TODO: add actual parsing of input instructions
    std::vector<Instruction> instructions = {{type : InstructionType::Append, arg1 : '5'},
                                             {type : InstructionType::Multiply, arg1 : '7'},
                                             {type : InstructionType::Multiply, arg1 : '6'},
                                             {type : InstructionType::Replace, arg1 : '1', arg2 : '9'},
                                             {type : InstructionType::Octal},
                                             {type : InstructionType::Backspace},
                                             {type : InstructionType::Append, arg1 : '9'},
                                             {type : InstructionType::Divide, arg1 : '2'},
                                             {type : InstructionType::Replace, arg1 : '0', arg2 : '8'}};

    // for (auto instruction : instructions) {
    //     if (instruction.type == InstructionType::Append) {
    //         std::cout << "Append instruction found" << std::endl;
    //     }
    // }

    std::string output = "0";
    output = processInstruction(output, {type : InstructionType::Append, arg1 : '2'});
    output = processInstruction(output, {type : InstructionType::Multiply, arg1 : '4'});
    output = processInstruction(output, {type : InstructionType::Append, arg1 : '1'});
    output = processInstruction(output, {type : InstructionType::Divide, arg1 : '2'});
    output = processInstruction(output, {type : InstructionType::Octal});
    output = processInstruction(output, {type : InstructionType::Backspace});
    output = processInstruction(output, {type : InstructionType::Backspace});
    // output = processInstruction(output, {type : InstructionType::Backspace});

    std::cout << "'" << output << "'" << std::endl;

    for (auto instruction : instructions) {
        std::cout << instructionToString(instruction);
    }
    std::cout << std::endl;

    std::unordered_set<int> unique_results;

    for (int i = 0; i < instructions.size(); i++) {
        for (int j = 0; j < instructions.size(); j++) {
            for (int k = 0; k < instructions.size(); k++) {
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

    for (int i = 0; i < instructions.size(); i++) {
        for (int j = 0; j < instructions.size(); j++) {
            std::string output = "0";
            output = processInstruction(output, instructions[i]);
            output = processInstruction(output, instructions[j]);
            std::cout << output << ": " << instructionToString(instructions[i]) << instructionToString(instructions[j])
                      << std::endl;
        }
        unique_results.insert(std::stoi(output));
    }

    for (int i = 0; i < instructions.size(); i++) {
        std::string output = "0";
        output = processInstruction(output, instructions[i]);
        std::cout << output << ": " << instructionToString(instructions[i]) << std::endl;
        unique_results.insert(std::stoi(output));
    }

    int sum = 0;

    for (auto result : unique_results) {
        std::cout << result << std::endl;
        sum += result;
    }

    std::cout << "Total: " << sum << std::endl;
}