#include "day_7.hpp"
#include <iostream>
#include <map>
#include <regex>
#include <sstream>

std::pair<int32_t, int32_t> find_location(std::string key, std::map<std::string, std::string>* lookup_map) {


	std::pair<int32_t, int32_t> location;
	std::string location_str = lookup_map->at(key);
	std::smatch base_match;

	std::cout << "trying " << key << " -> " << location_str << std::endl;

	if (std::regex_match(location_str, base_match, std::regex("at (\\d+),(\\d+)"))) {
		int32_t x = std::atoi(base_match[1].str().c_str());
		int32_t y = std::atoi(base_match[2].str().c_str());
		return {x, y};
	}

	if (std::regex_match(location_str, base_match, std::regex("\\+?(-?\\d+),\\+?(-?\\d+) from ([A-Z]+)"))) {
		int32_t x_offset = std::atoi(base_match[1].str().c_str());
		int32_t y_offset = std::atoi(base_match[2].str().c_str());
		std::cout << "as" << std::endl;
		std::pair<int32_t, int32_t> from_location = find_location(base_match[3].str(), lookup_map);
		std::cout << base_match[3].str() << " is at: " << from_location.first << "," << from_location.second << std::endl;
		return {from_location.first + x_offset, from_location.second + y_offset};
	}

	if (std::regex_match(location_str, base_match, std::regex("between ([A-Z]+) and ([A-Z]+)"))) {
		std::pair<int32_t, int32_t> a_location = find_location(base_match[1].str(), lookup_map);
		std::cout << base_match[1].str() << " is at: " << a_location.first << "," << a_location.second << std::endl;
		std::pair<int32_t, int32_t> b_location = find_location(base_match[2].str(), lookup_map);
		std::cout << base_match[2].str() << " is at: " << b_location.first << "," << b_location.second << std::endl;

		return {(a_location.first + b_location.first) / 2, (a_location.second + b_location.second) / 2};
	}

	std::cerr << "Failed to parse location " << location_str << std::endl;
	std::exit(1);
}

void solve_202607(std::string input) {

//	input = "\
//A is at 10606,13707\n\
//B is +17,-161 from A\n\
//C is -91,+60 from D\n\
//E is at 10379,13888\n\
//G is +0,-0 from H\n\
//SHOVEL is between F and C\n\
//F is at 9960,13817\n\
//D is between E and B";

	// build lookup map
	std::map<std::string, std::string> lookup_map;

	std::stringstream ss = std::stringstream(input);
	for (std::string entry; std::getline(ss, entry, '\n');) {
		std::smatch base_match;

		if (std::regex_match(entry, base_match, std::regex("([A-Z]+) is (.*)"))) {
			std::string name = base_match[1].str();
			std::string location = base_match[2].str();

			lookup_map[name] = location;
			continue;
		} 
		std::cerr << "Failed to parse entry " << entry << std::endl;
		std::exit(1);
	}

	std::pair<int32_t, int32_t> shovel_location = find_location("SHOVEL", &lookup_map);
	std::cout << "Part 1: " << shovel_location.first << "," << shovel_location.second << std::endl;
}
