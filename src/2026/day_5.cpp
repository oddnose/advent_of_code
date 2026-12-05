#include "day_5.hpp"
#include <cstdint>
#include <cstdio>
#include <iostream>
#include <regex>
#include <set>
#include <sstream>
#include <vector>

uint64_t parse_button(std::string button, uint64_t old_result) {

	std::smatch base_match;

	// [A]
	if (std::regex_match(button, base_match, std::regex("\\[(\\d+)\\]\\s?"))) {
		std::string a = base_match[1].str();

		if (old_result == 0) {
			return std::atoi(a.c_str());
		} 
		std::string current_val = std::to_string(old_result);
		current_val += a;
		return std::atoi(current_val.c_str());
	}

	// [*A]
	if (std::regex_match(button, base_match, std::regex("\\[\\*(\\d+)\\]\\s?"))) {
		uint64_t a = std::atoi(base_match[1].str().c_str());
		return old_result * a;
	}

	// [/A]
	if (std::regex_match(button, base_match, std::regex("\\[/(\\d+)\\]\\s?"))) {
		uint64_t a = std::atoi(base_match[1].str().c_str());
		return old_result / a;
	}

	// [A->B]
	if (std::regex_match(button, base_match, std::regex("\\[(\\d+)->(\\d+)\\]\\s?"))) {
		std::string current_val = std::to_string(old_result);
		std::string a = base_match[1].str();
		std::string b = base_match[2].str();

		std::string new_val = std::regex_replace(current_val, std::regex(a), b);
		return std::atoi(new_val.c_str());
	}

	// [oct]
	if (std::regex_match(button, base_match, std::regex("\\[oct\\]\\s?"))) {
		std::stringstream new_res;
		new_res << std::oct << old_result;
		return std::atoi(new_res.str().c_str());
	}

	// [bksp]
	if (std::regex_match(button, base_match, std::regex("\\[bksp\\]\\s?"))) {
		return old_result / 10;
	}

	std::cerr << "Invalid button: " << button << std::endl;
	exit(1);
}

// Finds permutations by calling the function recursively until the current permutation has the desired size.
// At that point, it is added to the result list. Then the last element is removed from the permutation in order
// to add a new permutation with a different last element.
void find_permutation(std::vector<std::string> buttons, std::vector<std::string> current_permutation, std::vector<std::vector<std::string>>* result, size_t permutation_size) {

	if (current_permutation.size() == permutation_size) {
		result->push_back(current_permutation);
		return;
	}

	for (std::string b : buttons) {
		current_permutation.push_back(b);
		find_permutation(buttons, current_permutation, result, permutation_size);

		current_permutation.pop_back();
	}
}

// TODO: Should be possible to use this way for part 1 as well, with the addition of keeping track of number of
// button presses. It worked for the examples and part 2, but not with the actual input for some reason. 
void find_all_possible_sums(std::vector<std::string> buttons, uint64_t current_sum, std::set<uint64_t>* result) {

	for (std::string b : buttons) {
		uint64_t new_sum = parse_button(b, current_sum);
		if (new_sum == current_sum || new_sum >= 10000 || result->contains(new_sum)) {
			continue;
		}

		result->insert(new_sum);

		find_all_possible_sums(buttons, new_sum, result);
	}
}

void solve_202605(std::string input) {

	std::stringstream ss = std::stringstream(input);
	std::vector<std::string> buttons;
	for (std::string button; getline(ss, button, ' ');) {
		buttons.push_back(button);
	}

	std::vector<std::vector<std::string>> permutations;

	// Finds all permutations up to a size of 3 recursively
	for (size_t i = 1; i <= 3; i++) {
		find_permutation(buttons, {}, &permutations, i);
	}

	std::set<uint64_t> part_1_result;
	part_1_result.insert(0); // Case where you press 0 buttons

	for (std::vector<std::string> sequence : permutations) {

		uint64_t result = 0;

		for (std::string button : sequence) {
			result = parse_button(button, result);
		}
		part_1_result.insert(result);
	}

	uint64_t part_1_sum = 0;
	for (uint64_t r : part_1_result) {
		part_1_sum += r;
	}

	std::cout << "Part 1: " << part_1_sum << std::endl;

	std::set<uint64_t> part_2_result;
	part_2_result.insert(0);
	find_all_possible_sums(buttons, 0, &part_2_result);

	uint64_t all_possible_sums = 0;
	for (uint64_t r : part_2_result) {
		all_possible_sums += r;
	}

	std::cout << "Part 2: " << all_possible_sums << std::endl;

}
