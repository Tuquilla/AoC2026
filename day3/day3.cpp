#include <iostream>
#include <sstream>

#include "../utils/input_reader.h"


int checkForSquares(const std::vector<std::vector<char>>& forest_patch, int start, int vertical_index) {
    int square_counter = 0;
    for (int horizontal_index = start + 1; horizontal_index < forest_patch[vertical_index].size(); horizontal_index++) {
        if (forest_patch[vertical_index][horizontal_index] == '#') {
            int distance = horizontal_index-start;
            // return if out of bound
            if (forest_patch.size() <= vertical_index + distance) {
                continue;
            }
            // check bottom left and right corner
            if (forest_patch[vertical_index+distance][start] == '#' && forest_patch[vertical_index+distance][horizontal_index] == '#') {
                square_counter++;
            }
        }
    }
    return square_counter;
}

bool isSquare(int vertical_index, int horizontal_index, int distX2_3, int distY2_3, const std::vector<std::vector<char>>& forest_patch) {
    bool isSquare = false;
    try {
        // Check 3rd
        if (forest_patch.at(vertical_index).at(horizontal_index) == '#') {
            isSquare = true;
        }
        // Check 4th corner
        int distX3_4 = distY2_3 * -1;
        int distY3_4 = distX2_3 * 1;
        int new_vertical_index = vertical_index + distY3_4;
        int new_horizontal_index = horizontal_index + distX3_4;
        if (forest_patch.at(new_vertical_index).at(new_horizontal_index) == '#' && isSquare == true) {
            isSquare = true;
        } else {
            isSquare = false;
        }
    } catch (const std::out_of_range& ex) {
        // corner is out of bound
        isSquare = false;
        return isSquare;
    }
    // one corner is not a forrest
    return isSquare;
}

int checkForAllSquares(const std::vector<std::vector<char>>& forest_patch, int start_horizontal_index, int start_vertical_index) {
    int square_counter = 0;
    for (int vertical_index = start_vertical_index; vertical_index < forest_patch.size(); vertical_index++) {
        for (int horizontal_index = start_horizontal_index+1; horizontal_index < forest_patch[vertical_index].size(); horizontal_index++) {
            // skip start field
            if (vertical_index == start_vertical_index) {
                continue;
            }
            // Check 2nd corner
            if (forest_patch[vertical_index][horizontal_index] == '#') {
                int distX1_2 = horizontal_index - start_horizontal_index;
                int distY1_2 = vertical_index - start_vertical_index;
                int distX2_3 = distY1_2 * -1;
                int distY2_3 = distX1_2 * 1;
                int new_vertical_index = vertical_index + distY2_3;
                int new_horizontal_index = horizontal_index + distX2_3;
                if (isSquare(new_vertical_index, new_horizontal_index, distX2_3, distY2_3, forest_patch)) {
                    square_counter++;
                }
            }
        }
    }
    return square_counter;
}

int main() {
    std::vector<std::string> input_data = readInput("../day3/input.txt");

    // Part 1
    std::vector<std::vector<char>> forest_patch;
    for (const auto& line : input_data) {
        std::vector<char> horizontal = {};

        for (const auto& c : line) {
            horizontal.push_back(c);
        }
        forest_patch.push_back(horizontal);
    }

    int square_counter = 0;
    for (int vertical_index = 0; vertical_index < forest_patch.size(); vertical_index++) {
        for (int horizontal_index = 0; horizontal_index < forest_patch[vertical_index].size(); horizontal_index++) {
            if (forest_patch[vertical_index][horizontal_index] == '#') {
                square_counter += checkForSquares(forest_patch, horizontal_index, vertical_index);
            }
        }
    }
    std::cout << "The forest patch has " << square_counter << " squares" << std::endl;

    // Part 2
    square_counter = 0;
    for (int vertical_index = 0; vertical_index < forest_patch.size(); vertical_index++) {
        for (int horizontal_index = 0; horizontal_index < forest_patch[vertical_index].size(); horizontal_index++) {
            if (forest_patch[vertical_index][horizontal_index] == '#') {
                square_counter += checkForSquares(forest_patch, horizontal_index, vertical_index);
            }
        }
    }
    for (int vertical_index = 0; vertical_index < forest_patch.size(); vertical_index++) {
        for (int horizontal_index = 0; horizontal_index < forest_patch[vertical_index].size(); horizontal_index++) {
            // 1st corner
            if (forest_patch[vertical_index][horizontal_index] == '#') {
                square_counter += checkForAllSquares(forest_patch, horizontal_index, vertical_index);
            }
        }
    }
    std::cout << "The forest patch has " << square_counter << " squares in all directions" << std::endl;
}