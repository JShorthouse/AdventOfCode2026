#include <string>

enum InstructionType {
    Add,
    Mod,
    Oct,
};

struct instruction {
    InstructionType type;
    std::string arg1;
    std::string arg2;
};