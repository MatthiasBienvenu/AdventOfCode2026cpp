

#include <algorithm>
#include <fstream>
#include <iostream>
#include <iterator>

int process(const std::string &barcode) {
  int instruction_count{0};
  bool is_pattern_viable{false};

  while (!is_pattern_viable) {
    ++instruction_count;
    std::string pattern(instruction_count, '?');
    is_pattern_viable = true;

    for (std::size_t i{0}; i < barcode.size(); ++i) {
      if (barcode[i] == '?')
        continue;

      if (pattern[i % instruction_count] != '?' &&
          pattern[i % instruction_count] != barcode[i]) {
        is_pattern_viable = false;
        break;
      }

      pattern[i % instruction_count] = barcode[i];
    }
  }
  return instruction_count;
}

int main() {
  std::ifstream f("input");

  int total_instructions{0};
  std::string line;
  std::string all_lines;

  while (std::getline(f, line)) {
    total_instructions += process(line);
    all_lines += line;
  }

  std::cout << "Part I: " << total_instructions << "\n";

  std::cout << "Part2: " << process(all_lines) << "\n";
}
