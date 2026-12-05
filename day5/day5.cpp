#include <iostream>
#include <numeric>
#include <set>
#include <sstream>

#include "../utils/input_reader.h"

int append(int number, std::string input) {

    if (number == 0) {
        return stoi(input);
    }
    return stoi(std::to_string(number).append(input));

}

int multiply(int number, std::string input) {
    return number * stoi(input);
}

int divide(int number, std::string input) {
    return number / stoi(input);
}

int replace(int number, std::string input) {
    size_t pos_1 = input.find("->");

    char to_be_replaced = input.substr(0, pos_1)[0];
    char replacor = input.substr(pos_1 + 2, input.size())[0];

    std::string number_string = std::to_string(number);

    std::replace(number_string.begin(), number_string.end(), to_be_replaced, replacor);
    return stoi(number_string);

}

int octal(int number) {
    std::stringstream ss;
    ss << std::oct << number;
    return stoi(ss.str());
}

int removeRight(int number) {
    if (number == 0) {
        return 0;
    }
    return number /10;
}

int funcSelector(int number, std::string command) {
    if (command.size() == 1) {
        return append(number, command);
    }
    if (command.contains('*')) {
        command.erase(std::find(command.begin(), command.end(), '*'));
        return multiply(number, command);
    }
    if (command.contains('/')) {
        command.erase(std::find(command.begin(), command.end(), '/'));
        return divide(number, command);
    }
    if (command.contains("->")) {
        return replace(number, command);
    }
    if (command == "oct") {
        return octal(number);
    }
    if (command == "bksp") {
        return removeRight(number);
    }
}

void recursive(std::vector<std::string> &commands, int number, std::set<int> &result) {
    if (9999 - number < 0) {
        // number is bigger than 4 digits
        return;
    }
    // return if number already exists in set to prevent e.g. 10, 20, 10, 20, ...
    if (result.contains(number)) {
        return;
    }
    for (auto command : commands) {
        result.insert(number);
        int new_number = funcSelector(number, command);
        if (number == new_number) {
            continue;
        }
        recursive(commands, new_number, result);
    }
}

int main() {
    std::vector<std::string> input_data = readInput("../day5/input.txt");
    std::stringstream ss(input_data.at(0));
    std::string token;
    std::vector<std::string> commands = {};

    while (getline(ss, token, ' ')) {
        token.erase(std::find(token.begin(), token.end(), '['));
        token.erase(std::find(token.begin(), token.end(), ']'));
        commands.push_back(token);
    }

    // Part 1
    std::set<int> result = {};
    for (const auto& command_1 : commands) {
        int number = funcSelector(0, command_1);
        result.insert(number);
        for (const auto& command_2 : commands) {
            int number_2 = funcSelector(number, command_2);
            result.insert(number_2);
            for (const auto& command_3 : commands) {
                int number_3 = funcSelector(number_2, command_3);
                result.insert(number_3);
            }
        }
    }

    std:: cout << "Sum of number: " << std::reduce(result.begin(), result.end()) << std::endl;

    // Part 2
    bool repeat = true;
    std::set<int> result_part2 = {};
    int number = 0;
    recursive(commands, number, result_part2);

    std::cout << "Sum of number for part 2: " << std::reduce(result_part2.begin(), result_part2.end()) << std::endl;
}

