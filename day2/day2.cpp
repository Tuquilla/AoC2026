
#include <iostream>
#include <ostream>
#include "../utils/input_reader.h"

struct distance {
    int r;
    int o;
    int y;
    int g;
    int b;
    int v;
};

int priority(char c) {
    switch (c) {
        case 'r': return 0;
        case 'v': return 1;
        case 'b': return 2;
        case 'g': return 3;
        case 'y': return 4;
        case 'o': return 5;
        default:  return 6;
    }
}

bool comp(const char& a, const char& b) {
    return priority(a) < priority(b);
}

int measureDistance(const distance &start, const char end) {
    switch (end) {
        case 'r':
            return start.r;
        case 'o':
            return start.o;
        case 'y':
            return start.y;
        case 'g':
            return start.g;
        case 'b':
            return start.b;
        case 'v':
            return start.v;
        default:
            return 0;
    }
}

int main() {

    distance r = distance{.r = 6, .o = 1, .y = 2, .g = 3, .b = 4, .v = 5};
    distance o = distance{.r = 5, .o = 6, .y = 1, .g = 2, .b = 3, .v = 4};
    distance y = distance{.r = 4, .o= 5, .y = 6, .g = 1, .b = 2, .v = 3};
    distance g = distance{.r = 3, .o= 4, .y = 5, .g = 6, .b = 1, .v = 2};
    distance b = distance{.r = 2, .o= 3, .y = 4, .g = 5, .b = 6, .v = 1};
    distance v = distance{.r = 1, .o= 2, .y = 3, .g = 4, .b = 5, .v = 6};

    std::vector<std::string> input_data = readInput("../day2/input.txt");

    int distance_counter = 0;

    std::string input_string = input_data[0];
    input_string = "r" + input_string;

    // Part 1
    for (int i = 0; i < input_string.size()-1; i++) {
        char start = input_string[i];
        char end = input_string[i+1];
        switch (start) {
            case 'r':
                distance_counter += measureDistance(r, end);
                break;
            case 'o':
                distance_counter += measureDistance(o, end);
                break;
            case 'y':
                distance_counter += measureDistance(y, end);
                break;
            case 'g':
                distance_counter += measureDistance(g, end);
                break;
            case 'b':
                distance_counter += measureDistance(b, end);
                break;
            case 'v':
                distance_counter += measureDistance(v, end);
                break;
        }
    }
    std::cout << "Total traveled distance: " << distance_counter << std::endl;

    // Part 2 Rearrange String
    std::sort(input_string.begin(), input_string.end(), comp);

    distance_counter = 0;
    for (int i = 0; i < input_string.size()-1; i++) {
        char start = input_string[i];
        char end = input_string[i+1];
        switch (start) {
            case 'r':
                distance_counter += measureDistance(r, end);
                break;
            case 'o':
                distance_counter += measureDistance(o, end);
                break;
            case 'y':
                distance_counter += measureDistance(y, end);
                break;
            case 'g':
                distance_counter += measureDistance(g, end);
                break;
            case 'b':
                distance_counter += measureDistance(b, end);
                break;
            case 'v':
                distance_counter += measureDistance(v, end);
                break;
        }
    }
    std::cout << "Total traveled distance with rearranged order: " << distance_counter << std::endl;
}
