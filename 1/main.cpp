#include <algorithm>
#include <fstream>
#include <iostream>
#include <unordered_map>
#include <vector>

int main() {
  std::unordered_map<int, int> counts_map;
  std::ifstream input("input");

  int i;
  while (input >> i) {
    ++counts_map[i];
  }

  std::vector<std::pair<int, int>> counts(counts_map.begin(), counts_map.end());

  std::nth_element(
      counts.begin(), counts.begin() + 3, counts.end(),
      [](const auto &a, const auto &b) { return a.second > b.second; });

  std::cout << "part I : "
            << (counts[0].first * counts[1].first * counts[2].first) << "\n";

  std::nth_element(
      counts.begin(), counts.begin() + 3, counts.end(),
      [](const auto &a, const auto &b) { return a.second < b.second; });

  std::cout << "part II : "
            << (counts[0].first * counts[1].first * counts[2].first) << "\n";
}
