#include <algorithm>
#include <array>
#include <cmath>
#include <fstream>
#include <iostream>
#include <map>
#include <ranges>
#include <stdexcept>
#include <unordered_set>
#include <vector>

void add_edge(std::vector<std::vector<std::size_t>> &adjacencies, std::size_t a,
              std::size_t b) {
  if (std::max(a, b) >= adjacencies.size()) {
    adjacencies.resize(std::max(a, b) + 1);
  }
  adjacencies[a].push_back(b);
  adjacencies[b].push_back(a);
}

int main() {
  std::ifstream f("input");
  std::size_t node1, node2;

  std::vector<std::vector<std::size_t>> adjacencies;

  while (f >> node1) {
    if (f.get() != '-') {
      throw std::invalid_argument("could not parse the line");
    }

    while (f >> node2) {
      add_edge(adjacencies, node1, node2);
      if (f.get() != ',') {
        break;
      }
    }
  }

  auto count = static_cast<std::size_t>(std::ranges::count_if(
      adjacencies, [](const auto &adj) { return !adj.empty(); }));
  auto n = static_cast<std::size_t>(std::sqrt(count));

  // Part I

  std::size_t corner{
      *std::ranges::find_if(std::views::iota(0uz, adjacencies.size()),
                            [&adjacencies](std::size_t node) {
                              return adjacencies[node].size() == 2;
                            })};

  std::vector<std::size_t> grid(n * n);
  std::unordered_set<std::size_t> treated{corner};

  // build the first line
  auto cur_node{corner};
  grid[0] = cur_node;
  for (std::size_t j{1}; j < n; ++j) {
    cur_node = *std::find_if(
        adjacencies[cur_node].begin(), adjacencies[cur_node].end(),
        [&adjacencies, &treated](std::size_t node) {
          return adjacencies[node].size() <= 3 && !treated.contains(node);
        });

    grid[j] = cur_node;
    treated.insert(cur_node);
  }

  for (std::size_t i{1}; i < n; ++i) {
    for (std::size_t j{0}; j < n; ++j) {
      std::size_t previous_node{grid[(i - 1) * n + j]};
      std::size_t new_node = *std::find_if(
          adjacencies[previous_node].begin(), adjacencies[previous_node].end(),
          [&treated](std::size_t node) { return !treated.contains(node); });

      grid[i * n + j] = new_node;
      treated.insert(new_node);
    }
  }

  std::cout << "Part I: " << grid[n / 2 * n + n / 2] << "\n";

  // Part II

  struct Vec {
    int i, j;

    Vec operator+(const Vec &o) { return {.i = i + o.i, .j = j + o.j}; }
    Vec operator-(const Vec &o) { return {.i = i - o.i, .j = j - o.j}; }
    Vec operator*(int x) { return {.i = i * x, .j = j * x}; }
    Vec operator/(int x) { return {.i = i / x, .j = j / x}; }
    // int dot(const Vec &o) { return i * o.i + j * o.j; }
    // int norm() { return i * i + j * j; }
  };

  Vec v1_world{47, 30};
  Vec v2_world{29, 59};
  Vec v3_world{56, 35};

  Vec u_world{v2_world - v1_world};
  Vec v_world{v3_world - v1_world};

  std::size_t idx2026{*std::ranges::find_if(
      std::views::iota(0uz, grid.size()),
      [&grid](std::size_t i) { return grid[i] == 2026; })};
  std::size_t idx1{
      *std::ranges::find_if(std::views::iota(0uz, grid.size()),
                            [&grid](std::size_t i) { return grid[i] == 1; })};
  std::size_t idx2{
      *std::ranges::find_if(std::views::iota(0uz, grid.size()),
                            [&grid](std::size_t i) { return grid[i] == 2; })};
  std::size_t idx3{
      *std::ranges::find_if(std::views::iota(0uz, grid.size()),
                            [&grid](std::size_t i) { return grid[i] == 3; })};
  Vec v1{static_cast<int>(idx1 / n), static_cast<int>(idx1 % n)};
  Vec v2{static_cast<int>(idx2 / n), static_cast<int>(idx2 % n)};
  Vec v3{static_cast<int>(idx3 / n), static_cast<int>(idx3 % n)};
  Vec v2026{static_cast<int>(idx2026 / n), static_cast<int>(idx2026 % n)};

  Vec u{v2 - v1};
  Vec v{v3 - v1};
  Vec w{v2026 - v1};

  // solve the w = a*u + b*v system
  // which is just a simple 2*2 system
  // the inverse of the matrix (u|v) is
  //
  // v.j -v.i
  // -u.j u.i
  //
  // divided by det = u.i*v.j - u.j*v.i

  int det{u.i * v.j - u.j * v.i};

  int a_times_det{(v.j * w.i - v.i * w.j)};
  int b_times_det{(-u.j * w.i + u.i * w.j)};

  Vec v2026_world{v1_world +
                  (u_world * a_times_det + v_world * b_times_det) / det};

  std::cout << "Part II: " << v2026_world.i << "," << v2026_world.j << "\n";
}
