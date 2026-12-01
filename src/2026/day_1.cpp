#include "day_1.hpp"
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <map>
#include <vector>
#include <sstream>
#include <string>

void solve_202601(std::string input) {

	std::map<uint16_t, uint16_t> frequency_map;

	std::istringstream ss(input);
	for (std::string line; std::getline(ss, line);) {

		frequency_map[std::stoi(line)]++;
	}

	std::vector<std::pair<uint16_t, uint16_t>> pairs;
	for (auto const& [key, val] : frequency_map) {
		pairs.push_back({val, key});
	}
	std::sort(pairs.begin(), pairs.end());

	std::cout << "Part 1: " << (pairs[pairs.size() - 1].second * pairs[pairs.size() - 2].second * pairs[pairs.size() - 3].second) << std::endl;
	std::cout << "Part 2: " << (pairs[0].second * pairs[1].second * pairs[2].second) << std::endl;
}


