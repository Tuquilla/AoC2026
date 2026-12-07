#include <algorithm>
#include <iostream>
#include <map>
#include <numeric>
#include <set>
#include <sstream>

#include "../utils/input_reader.h"


int main() {
    std::vector<std::string> input_data = readInput("../day6/input.txt");

    // Part 1
    std::map<int, std::set<int>> input;
    for (auto& line : input_data) {
        std::stringstream outer_stream(line);
        std::string outer_token;
        int first = 0;
        int light;
        while (getline(outer_stream, outer_token, '-')) {
            if (first == 0) {
                light = std::stoi(outer_token);
                input[light] = std::set<int>();
            } else {
                std::stringstream inner_stream(outer_token);
                std::string inner_token;
                while (getline(inner_stream, inner_token, ',')) {
                    int connected_lights = std::stoi(inner_token);
                    input[light].insert(connected_lights);
                }

            }
            first++;
        }
    }

    std::map<int, std::set<int>> lights {};
    while (!input.empty()) {
        lights.clear();
        for (auto& line : input) {
            for (auto connected_light: line.second) {
                lights[line.first].insert(connected_light);
                lights[connected_light].insert(line.first);
            }
        }

        std::vector<int> numbers_to_erase = {};
        for (auto& light : lights) {
            if (light.second.size() < 4) {
                numbers_to_erase.push_back(light.first);
                auto iterator = input.find(light.first);
                if (iterator != input.end()) {
                    input.erase(iterator);
                }
            }
        }

        for (auto& number : numbers_to_erase) {
            for (auto& input_lights: input) {
                input_lights.second.erase(number);
            }
            std::erase_if(input, [](const auto& element) {
                 return element.second.size() == 0;
             });
        }
    }

    for (auto& light: lights) {
        if (light.second.size() == 4) {
            std::cout << "Light in the center: " << light.first << std::endl;
        }
    }

    // Part 2
    std::map<int, std::set<int>> input_part2;
    for (auto& line : input_data) {
        std::stringstream outer_stream(line);
        std::string outer_token;
        int first = 0;
        int light;
        while (getline(outer_stream, outer_token, '-')) {
            if (first == 0) {
                light = std::stoi(outer_token);
                input[light] = std::set<int>();
            } else {
                std::stringstream inner_stream(outer_token);
                std::string inner_token;
                while (getline(inner_stream, inner_token, ',')) {
                    int connected_lights = std::stoi(inner_token);
                    input[light].insert(connected_lights);
                }

            }
            first++;
        }
    }
    std::map<int, std::set<int>> lights_part2 {};
    for (auto& line : input_part2) {
        for (auto connected_light: line.second) {
            lights_part2[line.first].insert(connected_light);
            lights_part2[connected_light].insert(line.first);
        }
    }
}