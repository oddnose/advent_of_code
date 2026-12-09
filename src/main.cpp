#include "2026/day_1.hpp"
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <unistd.h>
#include "2026/day_1.hpp"
#include "2026/day_2.hpp"
#include "2026/day_3.hpp"
#include "2026/day_4.hpp"
#include "2026/day_5.hpp"
#include "2026/day_6.hpp"
#include "2026/day_7.hpp"
#include "2026/day_8.hpp"


void find_day(std::string day, std::string input_file) {

	std::map<std::string, void(*)(std::string)> lookup_map;
	lookup_map["202601"] = solve_202601;
	lookup_map["202602"] = solve_202602;
	lookup_map["202603"] = solve_202603;
	lookup_map["202604"] = solve_202604;
	lookup_map["202605"] = solve_202605;
	lookup_map["202606"] = solve_202606;
	lookup_map["202607"] = solve_202607;
	lookup_map["202608"] = solve_202608;

	if (!lookup_map.contains(day)) {
		std::cerr << "Invalid day" << std::endl;
		exit(1);
	}

	std::ifstream file(input_file);
	if (!file.is_open()) {
		std::cerr << "Failed to open input file " << input_file << std::endl;
		exit(1);
	}

	std::string input;
	std::string line;
	while (std::getline(file, line)) {
		input += line + "\n";
	}
	file.close();

	lookup_map[day](input);
}

int main(int argc, char* argv[]) {

	std::string day;
	std::string input_file;

	int option;
	while ((option = getopt(argc, argv, "d:i:")) != -1) {
		switch (option) {
			case 'd': {
				day = optarg;
				break;
			}
			case 'i': {
				input_file = optarg;
				break;
			}
			default: {
				std::cerr << "Unknown flag" << std::endl;
				exit(1);
			}
		}
	}

	if (day == "" || input_file == "") {
		std::cerr << "Incorrect input" << std::endl;
		exit(1);
	}

	find_day(day, input_file);
}
