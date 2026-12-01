#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <queue>
#include <vector>
#include <utility>

int main() {
  std::ifstream input("input.txt");
  if (!input.is_open()) {
    std::cerr << "solution.cpp: can't open input.txt\n";
    return 1;
  }
  
  std::unordered_map<std::string, int> freqMap;
  std::string id_num;
  while (std::getline(input, id_num)) {
    ++freqMap[id_num];
  }

  std::vector<std::pair<int, std::string>> heapPairs;
  heapPairs.reserve(freqMap.size());
  for (const auto& [key, val] : freqMap) {
    heapPairs.emplace_back(val, key);
  }

  std::priority_queue<std::pair<int, std::string>> maxHeap{
    heapPairs.begin(), heapPairs.end()
  };

  int product{1};
  for (int i{}; i < 3; ++i) {
    auto [val, key] = maxHeap.top();
    maxHeap.pop();
    std::cout << key << " appeared " << val << " times.\n";
    product *= std::stoi(key);
  }
  
  std::cout << "The product of the most frequent IDs is " << product << '\n';
  return 0;
}

