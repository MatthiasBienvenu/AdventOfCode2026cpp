#include <cmath>
#include <fstream>
#include <iostream>
#include <regex>
#include <string>
#include <unordered_map>
#include <vector>

struct Equation {
  std::vector<std::pair<int, double>> terms;
  double rhs_x, rhs_y;
};

int main() {
  std::ifstream f("input");
  std::string line;
  std::regex at_re("([A-Z]+) is at ([+-]?\\d+),([+-]?\\d+)");
  std::regex from_re("([A-Z]+) is ([+-]?\\d+),([+-]?\\d+) from ([A-Z]+)");
  std::regex btw_re("([A-Z]+) is between ([A-Z]+) and ([A-Z]+)");
  std::smatch m;

  std::unordered_map<std::string, int> var_ids;
  auto get = [&](const std::string &s) {
    return var_ids.try_emplace(s, (int)var_ids.size()).first->second;
  };
  std::vector<Equation> equations;

  while (std::getline(f, line)) {
    while (!line.empty() && (line.back() == '\r' || line.back() == ' '))
      line.pop_back();
    if (std::regex_match(line, m, at_re)) {
      equations.push_back({{{get(m[1]), 1}}, std::stod(m[2]), std::stod(m[3])});
    } else if (std::regex_match(line, m, from_re)) {
      equations.push_back({{{get(m[1]), 1}, {get(m[4]), -1}},
                           std::stod(m[2]),
                           std::stod(m[3])});
    } else if (std::regex_match(line, m, btw_re)) {
      equations.push_back(
          {{{get(m[1]), 2}, {get(m[2]), -1}, {get(m[3]), -1}}, 0, 0});
    } else
      std::cerr << "unmatched: " << line << "\n";
  }

  int n = var_ids.size(), r = equations.size();
  // augmented matrix: n coeffs | x rhs | y rhs
  std::vector<std::vector<double>> a(r, std::vector<double>(n + 2, 0));
  for (int i = 0; i < r; i++) {
    for (auto [v, c] : equations[i].terms)
      a[i][v] += c;
    a[i][n] = equations[i].rhs_x;
    a[i][n + 1] = equations[i].rhs_y;
  }

  // Gauss-Jordan
  std::vector<int> pivot_row_of_col(n, -1);
  int row = 0;
  for (int col = 0; col < n && row < r; col++) {
    int best = row;
    for (int i = row; i < r; i++)
      if (std::fabs(a[i][col]) > std::fabs(a[best][col]))
        best = i;
    if (std::fabs(a[best][col]) < 1e-9)
      continue;
    std::swap(a[row], a[best]);
    double p = a[row][col];
    for (auto &v : a[row])
      v /= p;
    for (int i = 0; i < r; i++) {
      if (i == row || std::fabs(a[i][col]) < 1e-12)
        continue;
      double k = a[i][col];
      for (int j = col; j < n + 2; j++)
        a[i][j] -= k * a[row][j];
    }
    pivot_row_of_col[col] = row++;
  }

  auto report = [&](const char *label, const std::string &name) {
    int c = var_ids.at(name), pr = pivot_row_of_col[c];
    bool determined = pr >= 0;
    if (determined)
      for (int j = 0; j < n; j++)
        if (j != c && std::fabs(a[pr][j]) > 1e-9)
          determined = false;
    if (!determined) {
      std::cout << label << ": NOT uniquely determined\n";
      return;
    }
    std::cout << label << ": " << std::llround(a[pr][n]) << ","
              << std::llround(a[pr][n + 1]) << "  (raw " << a[pr][n] << ","
              << a[pr][n + 1] << ")\n";
  };
  report("Part I", "SHOVEL");
  report("Part II", "X");
}
