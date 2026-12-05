#include "day_4.hpp"
#include <cstdint>
#include <iostream>
#include <set>
#include <sstream>

uint16_t scan_barcode(std::string barcode) {
	uint16_t barcode_length = 0;
	for (int num_instructions = 1; num_instructions <= barcode.length(); num_instructions++) {

		bool success = true;

		for (int start_index = 0; start_index < barcode.length(); start_index++) {

			// Go through every index, with an increment of the number of instructions and add all valid codes (not ?) to the set
			// If the set is empty (only ?) or has a size of 1, all the instructions at those indecies match. 
			// If the same is true for every index in the barcode, the instruction size is valid
			std::set<char> unique_check;

			for (int curr_index = start_index; curr_index < barcode.length(); curr_index += num_instructions) {
				if (barcode[curr_index] != '?') {
					unique_check.insert(barcode[curr_index]);
				}
			}
			if (unique_check.size() > 1) {
				success = false;
				break;
			}
		}

		if (success) {
			return num_instructions;
		}
	}
	std::cerr << "Failed to find any valid length" << std::endl;
	exit(1);
}

void solve_202604(std::string input) {

	uint16_t total_length = 0;
	std::string complete_barcode;
	
	std::stringstream ss = std::stringstream(input);
	for (std::string barcode; getline(ss, barcode, '\n');) {
		total_length += scan_barcode(barcode);
		complete_barcode += barcode;
	}

	std::cout << "Part 1: " << total_length << std::endl;
	std::cout << "Part 2: " << scan_barcode(complete_barcode) << std::endl;
}
