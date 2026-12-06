#include <cassert>
#include <fstream>
#include <iostream>
#include <iterator>
#include <ranges>
#include <vector>

void part1(const std::vector<bool> &map, std::size_t M, std::size_t N) {
  int square_count{0};
  for (std::size_t i{0}; i < M; ++i) {
    std::vector<int> trees_j;
    for (std::size_t j{0}; j < N; ++j) {
      if (map[i * N + j]) {
        trees_j.push_back(j);
      }
    }

    for (auto [j1_idx, j1] : std::views::enumerate(trees_j)) {
      for (int j2 : trees_j | std::views::drop(j1_idx + 1) |
                        std::views::filter(
                            [i, j1, M](int j2) { return i + j2 - j1 < M; })) {
        int length{j2 - j1};
        if (map[(i + length) * N + j1] && map[(i + length) * N + j2]) {
          ++square_count;
        }
      }
    }
  }

  std::cout << "Part I: " << square_count << "\n";
}

struct Tree {
  std::size_t i, j;
};

void part2(const std::vector<bool> &map, std::size_t M, std::size_t N) {
  assert(M == N);
  int square_count{0};
  std::vector<Tree> trees;

  for (auto border = static_cast<std::ptrdiff_t>(N - 1); border >= 0;
       --border) {
    // find the new trees to add
    std::vector<Tree> new_trees;
    for (std::size_t i{0}; i < N; ++i) {
      if (map[i * N + border]) {
        new_trees.emplace_back(i, border);
      }
    }

    for (const auto &first_tree : new_trees) {
      for (const auto &second_tree : trees) {
        std::size_t delta_i = second_tree.i - first_tree.i;
        std::size_t delta_j = second_tree.j - first_tree.j;

        if (second_tree.i + delta_j < N && second_tree.j >= delta_i &&
            first_tree.i + delta_j < N && first_tree.j >= delta_i &&

            map[(second_tree.i + delta_j) * N + (second_tree.j - delta_i)] &&
            map[(first_tree.i + delta_j) * N + (first_tree.j - delta_i)]) {
          ++square_count;
        }
      }
    }

    // add the trees back
    trees.insert(trees.end(), new_trees.begin(), new_trees.end());
  }

  std::cout << "Part II: " << square_count << "\n";
}

int main() {
  std::ifstream f("input");
  std::vector<bool> map;
  std::size_t line_size{0};
  std::size_t n_parsed{0};
  char c;
  while (f.get(c)) {
    if (c == '\n') {
      if (line_size == 0) {
        line_size = n_parsed;
      }
    } else {
      assert(c == '.' || c == '#');
      map.push_back(c == '#');
      ++n_parsed;
    }
  }
  std::cout << "Parsed " << n_parsed << " and lines are of size " << line_size
            << std::endl;
  part1(map, map.size() / line_size, line_size);
  part2(map, map.size() / line_size, line_size);
}
