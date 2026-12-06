#include <array>
#include <cassert>
#include <fstream>
#include <iostream>
#include <unordered_map>

std::unordered_map<char, int> color2position{
    {'r', 0}, {'o', 1}, {'y', 2}, {'g', 3}, {'b', 4}, {'v', 5},
};
void part1() {
  std::ifstream f("input");

  int total_distance{0};
  int position{0};
  char color;

  while (f >> color) {
    int target{color2position[color]};
    int delta{(target - position + 6) % 6};
    if (delta == 0)
      delta = 6;

    assert((position + delta) % 6 == target % 6);

    position = target;
    total_distance += delta;
  }

  std::cout << "Part I: " << total_distance << "\n";
}

void part2() {
  std::ifstream f("input");

  int total_count{0};
  char color;
  std::array<int, 6> counts{};
  while (f >> color) {
    int target{color2position[color]};
    ++counts[target];
    ++total_count;
  }

  int total_distance{0};
  int position{0};
  for (; total_count > 0; --total_count) {
    int delta{6};
    while (counts[(position + delta) % 6] == 0) {
      --delta;
    }
    position = (position + delta) % 6;
    total_distance += delta;
    --counts[position];
  }

  std::cout << "Part II: " << total_distance << "\n";
}

int main() {
  part1();
  part2();
}
