#include <iostream>
#include <fstream>

int main(int argc, char* argv[]) {
  std::ifstream input(argc == 2 ? argv[1] : "input.txt");
  if (!input.is_open()) {
    std::cerr << "part2.cpp: couldn't open file\n";
    return 1;
  }

  int r{}, o{}, y{}, g{}, b{}, v{};
  char c_in;
  while (input >> c_in) {
    switch (c_in) {
      case 'r': ++r; break;
      case 'o': ++o; break;
      case 'y': ++y; break;
      case 'g': ++g; break;
      case 'b': ++b; break;
      case 'v': ++v; break;
      default: break;
    }
  }
  
  std::ofstream output("rearranged.txt");
  if (!output.is_open()) {
    std::cerr << "part2.cpp: could not open write file";
    return 1;
  }

  for (int i{}; i < r; ++i) { output << 'r'; }
  for (int i{}; i < v; ++i) { output << 'v'; }
  for (int i{}; i < b; ++i) { output << 'b'; }
  for (int i{}; i < g; ++i) { output << 'g'; }
  for (int i{}; i < y; ++i) { output << 'y'; }
  for (int i{}; i < o; ++i) { output << 'o'; }
  output.close();

  std::ifstream rearranged("rearranged.txt");
  if (!rearranged.is_open()) {
    std::cerr << "part2.cpp: could not open rearranged file";
    return 1;
  }

  std::string waypoints { "roygbv" };
  int distance{1};
  char c_out;
  while (rearranged >> c_out) {
    while (c_out != waypoints.at(distance % 6)) {
      ++distance;
    }
    ++distance;
  }
  
  std::cout << "This optimized robot would travel a total distance of " << --distance << ".\n";
  return 0;
}

