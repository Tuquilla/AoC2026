
#include "input_reader.h"
#include <iostream>
#include <fstream>
#include <string>

void readInput(const std::string& inputFile) {

  std::string input;
  std::ifstream InputFile(inputFile);

  while (getline (InputFile, input)) {
    std::cout << input;
  }

  InputFile.close();
}
