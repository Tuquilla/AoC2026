#include <iostream>
#include "../utils/input_reader.h"
#include <map>
using namespace std;

struct lineCounter {
  std::string number;
  int count;
};

bool comp(const lineCounter& a, const lineCounter& b) {
  return a.count > b.count;
}

int main() {

  std::vector<std::string> input_data = readInput("../day1/input.txt");

  // Part 1
  std::vector<lineCounter> count_map;
  for (const std::string& line : input_data) {
    // cout << line << endl;
    bool number_found = false;
    for (lineCounter& counter : count_map) {
      if (counter.number == line) {
        counter.count++;
        number_found = true;
        break;
      }
    }
    if (!number_found) {
      lineCounter counter{.number = line, .count = 1};
      count_map.push_back(counter);
    }
  }
  sort(count_map.begin(), count_map.end(), comp);
  cout << "three most common IDs:" << endl;
  cout << count_map[0].number << endl;
  cout << count_map[1].number << endl;
  cout << count_map[2].number << endl;
  cout << "Multiplied together: " << stoi(count_map[0].number) * stoi(count_map[1].number) * stoi(count_map[2].number) << endl;

  // Part 2
  cout << "Three least common IDs:" << endl;
  cout << count_map[count_map.size()-1].number << endl;
  cout << count_map[count_map.size()-2].number << endl;
  cout << count_map[count_map.size()-3].number << endl;
  cout << "Multiplied together: " << stoi(count_map[count_map.size()-1].number) * stoi(count_map[count_map.size()-2].number) * stoi(count_map[count_map.size()-3].number) << endl;
}
