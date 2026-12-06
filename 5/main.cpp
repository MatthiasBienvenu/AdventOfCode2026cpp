#include <format>
#include <fstream>
#include <iostream>
#include <numeric>
#include <regex>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <variant>
#include <vector>

struct Concatenate {
  int number;
};
struct Multiply {
  int number;
};
struct Divide {
  int number;
};
struct Replace {
  int from;
  int into;
};
struct Octal {};
struct Backspace {};
struct Identity {};

using Operation = std::variant<Concatenate, Multiply, Divide, Replace, Octal,
                               Backspace, Identity>;

struct Process {
  int number;
  int operator()(Concatenate op) {
    return std::stoi(std::to_string(number) + std::to_string(op.number));
  }
  int operator()(Multiply op) { return op.number * number; }
  int operator()(Divide op) { return number / op.number; }
  int operator()(Replace op) {
    auto str = std::to_string(number);
    for (char &c : str) {
      if (c == op.from + '0') {
        c = op.into + '0';
      }
    }
    return std::stoi(str);
  }
  int operator()(Octal op) { return std::stoi(std::format("{:o}", number)); }
  int operator()(Backspace op) { return number / 10; }
  int operator()(Identity op) { return number; }
};

void part1(const std::vector<Operation> &operations) {
  std::unordered_set<int> found_numbers;

  for (std::size_t choice1{0}; choice1 < operations.size(); ++choice1) {
    for (std::size_t choice2{0}; choice2 < operations.size(); ++choice2) {
      for (std::size_t choice3{0}; choice3 < operations.size(); ++choice3) {
        int number{0};

        for (const auto &op :
             {operations[choice1], operations[choice2], operations[choice3]}) {
          number = std::visit(Process{number}, op);
        }

        found_numbers.insert(number);
      }
    }
  }

  std::cout << "Part I: "
            << std::reduce(found_numbers.begin(), found_numbers.end()) << "\n";
}

void part2(const std::vector<Operation> &operations) {
  std::unordered_set<int> found_numbers;

  struct Entry {
    std::size_t choice;
    int number;
  };

  std::vector<Entry> choices{{0, 0}};

  while (!choices.empty()) {
    auto [choice_to_compute, previous_number]{choices.back()};

    int new_number{
        std::visit(Process{previous_number}, operations[choice_to_compute])};

    std::cout << "depth :" << choices.size() << " choice: " << choice_to_compute
              << " number : " << previous_number
              << " new_number: " << new_number << "\n";

    if (new_number >= 10'000 || found_numbers.contains(new_number)) {
      if (choice_to_compute == operations.size() - 1) {
        // we tried everything
        choices.pop_back();
      } else {
        // try another choice
        ++choices.back().choice;
      }
    } else {
      // go deeper
      found_numbers.insert(new_number);
      choices.emplace_back(0, new_number);
    }
  }

  std::cout << "Part II: "
            << std::reduce(found_numbers.begin(), found_numbers.end()) << "\n";
}

int main() {
  std::ifstream f("input");
  std::string word;
  std::vector<Operation> operations;

  std::cmatch m;
  static const std::regex concatenate{"\\[(\\d+)\\]"};
  static const std::regex multiply{"\\[\\*(\\d+)\\]"};
  static const std::regex divide{"\\[/(\\d+)\\]"};
  static const std::regex replace{"\\[(\\d+)->(\\d+)\\]"};

  auto arg = [&m](int i) { return std::stoi(m[i].str()); };

  while (f >> word) {
    if (std::regex_match(word.c_str(), m, concatenate)) {
      operations.push_back(Concatenate{arg(1)});
    } else if (std::regex_match(word.c_str(), m, multiply)) {
      operations.push_back(Multiply{arg(1)});
    } else if (std::regex_match(word.c_str(), m, divide)) {
      operations.push_back(Divide{arg(1)});
    } else if (std::regex_match(word.c_str(), m, replace)) {
      operations.push_back(Replace{arg(1), arg(2)});
    } else if (word == "[oct]") {
      operations.push_back(Octal{});
    } else if (word == "[bksp]") {
      operations.push_back(Backspace{});
    } else {
      throw std::invalid_argument(std::format("Could not parse \"{}\"", word));
    }
  }

  operations.push_back(Identity{});
  part1(operations);

  // part2 doesn't need this Identity at the end because it is a very well
  // programmed function :)
  operations.pop_back();
  part2(operations);
}
