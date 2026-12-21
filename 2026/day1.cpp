#include <algorithm>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <vector>

int computeProduct(
    const std::vector<std::pair<unsigned int, unsigned int>> &vec) {
  unsigned int product = 1;
  for (int i = 0; i < 3; i++) {
    product *= vec[i].first;
  }

  return product;
}

int main(int argc, char *argv[]) {
  std::ifstream is(argv[1]);

  std::map<unsigned int, unsigned int> idCounts;

  // count 3 most common integers in input
  for (std::string s; getline(is, s);) {
    if (s.empty()) {
      continue;
    }
    unsigned int id = stoi(s);
    if (idCounts.find(id) != idCounts.end()) {
      idCounts[id]++;
    } else {
      idCounts[id] = 0;
    }
  }

  std::vector<std::pair<unsigned int, unsigned int>> sorted(idCounts.begin(),
                                                            idCounts.end());
  // most common IDs (part 1)
  std::sort(sorted.begin(), sorted.end(),
            [](const auto &a, const auto &b) { return a.second > b.second; });

  // multiply together the 3 most common ID values
  std::cout << "part 1 answer: " << computeProduct(sorted) << std::endl;

  // least common IDs (part 1)
  std::sort(sorted.begin(), sorted.end(),
            [](const auto &a, const auto &b) { return a.second < b.second; });

  // multiply together the 3 least common ID values
  std::cout << "part 2 answer: " << computeProduct(sorted) << std::endl;

  return 0;
}
