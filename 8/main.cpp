#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>

std::string password(const std::string &seed, std::size_t start,
                     std::size_t length) {
  std::string s{seed};
  std::string result;

  // we could technically compute first_n and last_n exactly without the loop
  // but who cares
  std::size_t first_n{1};
  while (seed.size() + first_n * (first_n + 1) / 2 < start) {
    ++first_n;
  }
  --first_n;
  std::size_t first_start{seed.size() + first_n * (first_n - 1) / 2 + 1};

  std::size_t last_n{first_n};
  while (seed.size() + last_n * (last_n + 1) / 2 <= start + length) {
    ++last_n;
  }

  for (std::size_t n{1}; s.size() < 2 * last_n + 1; ++n) {
    std::string sub{s.substr(n - 1, n)};
    std::reverse(sub.begin(), sub.end());
    s += sub;
  }

  for (std::size_t n{first_n}; n <= last_n; ++n) {
    std::string sub{s.substr(n - 1, n)};
    std::reverse(sub.begin(), sub.end());
    result += sub;
  }

  return result.substr(start - first_start, length);
}

int main() {
  std::ifstream f("input");
  std::string seed;
  std::size_t start, length;

  std::string read;
  if ((!(f >> read) || read != "Seed:" || !(f >> seed)) ||
      (!(f >> read) || read != "Password" || !(f >> read) || read != "start:" ||
       !(f >> start)) ||
      (!(f >> read) || read != "Password" || !(f >> read) ||
       read != "length:" || !(f >> length))) {
    throw std::invalid_argument("Could not parse the file");
  }

  std::cout << "Part I: " << password(seed, start, length) << "\n";
  std::cout << "Part II: " << password(seed, start + 100000000000000, length)
            << "\n";
}
