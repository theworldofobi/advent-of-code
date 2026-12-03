#include <iostream>
#include <fstream>
#include <filesystem>
#include <set>
#include <cmath>
#include <vector>

using Tree = std::pair<size_t, size_t>;
using Trees = std::set<Tree>;

int computeSquares(const Trees& trees, size_t k, size_t n) {
  int total{};
  std::vector<Tree> squareVec;
  bool squareFound;

  for (const auto& t : trees) {
    const auto& [r, c] = t;
    squareVec = {
      {r + k, c}, {r, c + k}, {r + k, c + k}
    };

    squareFound = true;
    for (const auto& s : squareVec) {
      if (trees.find(s) == trees.end()) { 
        squareFound = false;
        break; 
      }
    }
    if (squareFound) { ++total; }
  }
  return total;
}

int main(int argc, char* argv[]) {
  std::string file { argc == 2 ? argv[1] : "input.txt" };

  std::filesystem::path byteCheck { file };
  std::uintmax_t bytes;
  try {
    bytes = std::filesystem::file_size(byteCheck);
    //std::cout << "Size = " << bytes << " bytes\n";
  } catch (const std::filesystem::filesystem_error& e) {
    std::cerr << "part1.cpp: " << e.what() << '\n';
  }

  std::ifstream input { file };
  if (!input.is_open()) {
    std::cerr << "part1.cpp: can't open file\n";
    return 1;
  }

  size_t n { std::floor(std::sqrt(bytes)) };
  Trees trees;
  //std::cout << n << " rows and " << n << " cols\n";

  char c;
  for (size_t i{}; i < n; ++i) {
    for (size_t j{}; j < n; ++j) {
      input >> c;
      if (c == '#') { trees.insert({i, j}); }
    }
  }
  /*
  for (const auto& t : trees) {
    std::cout << "{" << t.r << "," << t.c << "} ";
  }
  std::cout << '\n';
  */
  int numSquares{};
  for (size_t k{1}; k < n; ++k) {
    numSquares += computeSquares(trees, k, n);
  }
  
  std::cout << "There are " << numSquares << " squares in this forest.\n";
  
  return 0;
}

