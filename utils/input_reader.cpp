
#include "input_reader.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

std::vector<std::string> readInput(const std::string& inputFile) {

  std::string input;
  std::ifstream InputFile(inputFile);
  std::vector<std::string> input_data;

  while (getline (InputFile, input)) {
    // std::cout << input << std::endl;
    input_data.push_back(input);
  }

  InputFile.close();
  return input_data;
}
