
#include <iostream>
#include <ostream>

#include "../utils/input_reader.h"

int shortestDistanceToShelter(int distance_traveled, int min_distance, int start_vertical, int start_horizontal, std::vector<std::vector<char>>& field) {

    // Increase distance traveled
    distance_traveled++;

    // Stop
    if (field.at(start_vertical).at(start_horizontal) == 'S') {
        return distance_traveled;
    }

    // Mark already passed ways
    field.at(start_vertical).at(start_horizontal) = 'X';

    //Go up
    if (field.at(start_vertical-1).at(start_horizontal) == '.' || field.at(start_vertical-1).at(start_horizontal) == 'S') {
        int temp_min_distance = shortestDistanceToShelter(distance_traveled, min_distance, start_vertical-1, start_horizontal, field);
        if (temp_min_distance <= min_distance || min_distance < 0) {
            min_distance = temp_min_distance;
        }
    }
    //Go right
    if (field.at(start_vertical).at(start_horizontal+1) == '.' || field.at(start_vertical).at(start_horizontal+1) == 'S') {
        int temp_min_distance = shortestDistanceToShelter(distance_traveled, min_distance, start_vertical, start_horizontal+1, field);
        if (temp_min_distance <= min_distance || min_distance < 0) {
            min_distance = temp_min_distance;
        }
    }
    //Go down
    if (field.at(start_vertical+1).at(start_horizontal) == '.' || field.at(start_vertical+1).at(start_horizontal) == 'S') {
        int temp_min_distance = shortestDistanceToShelter(distance_traveled, min_distance, start_vertical+1, start_horizontal, field);
        if (temp_min_distance <= min_distance || min_distance < 0) {
            min_distance = temp_min_distance;
        }
    }
    //Go left
    if (field.at(start_vertical).at(start_horizontal-1) == '.' || field.at(start_vertical).at(start_horizontal-1) == 'S') {
        int temp_min_distance = shortestDistanceToShelter(distance_traveled, min_distance, start_vertical, start_horizontal-1, field);
        if (temp_min_distance <= min_distance || min_distance < 0) {
            min_distance = temp_min_distance;
            return min_distance;
        }
    }

    return min_distance;
}

int main() {
    std::vector<std::string> input_data = readInput("../day10/input.txt");

    std::vector<std::vector<std::vector<char>>> all_fields = {};

    std::vector<char> horizontal = {};
    std::vector<std::vector<char>> field = {};
    for (auto line : input_data) {
        if (!line.empty()) {
            for (char c : line) {
                horizontal.push_back(c);
            }
            field.push_back(horizontal);
            horizontal.clear();
        } else {
            all_fields.push_back(field);
            field.clear();
        }
    }

    long long multiply_of_instructions = 1;
    for (auto field : all_fields) {
        long long min_distance_total_per_field = 0;
        for (int ver = 0; ver < field.size(); ver++) {
            for (int hor = 0; hor < field[ver].size(); hor++) {
                if (field[ver][hor] == '@') {
                    min_distance_total_per_field += shortestDistanceToShelter(-1, -1, ver, hor, field);
                }
                std::cout << field.at(ver).at(hor);
            }
            std::cout << std::endl;
        }
        std::cout << "fewest instructions in region: " << min_distance_total_per_field << std::endl;
        multiply_of_instructions *= min_distance_total_per_field;
        std::cout << std::endl;
    }
    std::cout << "Multiply of minimal instructions " << multiply_of_instructions<< std::endl;
}