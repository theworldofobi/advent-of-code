#include <iostream>
#include <fstream>

int main(int argc, char* argv[]) {
  std::ifstream input(argc == 2 ? argv[1] : "input.txt");
  if (!input.is_open()) {
    std::cerr << "part1.cpp: couldn't open file\n";
    return 1;
  } 
  
  std::string waypoints { "roygbv" };
  int distance{1};
  char c;
  while (input >> c) {
    while (c != waypoints.at(distance % 6)) {
      ++distance;
    }
    ++distance;
  }
  
  std::cout << "This robot would travel a total distance of " << --distance << ".\n";
  return 0;
}

