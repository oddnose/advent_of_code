#include "day_8.hpp"
#include <iostream>
#include <regex>
#include <sstream>

std::string get_password(std::string seed, uint32_t password_start, uint32_t password_length, uint32_t step) {

	if (seed.size() >= password_start - 1 + password_length) {
		return seed.substr(password_start - 1, password_length);
	}

	std::string addition = seed.substr(step - 1, step);
	std::reverse(addition.begin(), addition.end());

	seed += addition;

	return get_password(seed, password_start, password_length, ++step);
}

void solve_202608(std::string input) {

	std::string seed;
	uint32_t password_start;
	uint32_t password_length;

	std::stringstream ss = std::stringstream(input);
	for (std::string line; std::getline(ss, line, '\n');) {
		std::smatch base_match;

		if (std::regex_match(line, base_match, std::regex("Seed: ([a-z]+)"))) {
			seed = base_match[1].str();
			continue;
		}
		if (std::regex_match(line, base_match, std::regex("Password start: (.*)"))) {
			password_start = std::atoi(base_match[1].str().c_str());
			continue;
		}
		if (std::regex_match(line, base_match, std::regex("Password length: (.*)"))) {
			password_length = std::atoi(base_match[1].str().c_str());
			continue;
		}
		std::cerr << "Couldn't parse line: " << line << std::endl;
		exit(1);
	}

	std::string password = get_password(seed, password_start, password_length, 1);
	std::cout << "Part 1: " << password << std::endl;

	uint64_t real_password_start = password_start + 100000000000000;
	std::stringstream real_password;

	for (int i = 0; i < password_length; i++) {

		// The index of the wanted character starting from the end of the seed. 
		// The amount of added characters after the seed at a certain step can be calculated with
		// the triangle number formula. When the amount of added characters exceed the modified_index,
		// that means that the character on that index was copied at the provided step.
		// We can from that calculate from where the character was copied from and get its index.
		// Then this index becomes the new modified_index, and we repeat this process until the value
		// becomes <= 0. This means at that point is was copied from the original seed itself.
		int64_t modified_index = i + real_password_start - seed.size();

		while (modified_index > 0) {
			uint64_t step_counter = 0;
			uint64_t sum = 0;
			while (sum < modified_index) {
				step_counter++;
				sum = step_counter * (step_counter + 1) / 2;
			}

			modified_index = step_counter + sum - modified_index - seed.size();
		}
		
		real_password << seed[modified_index + seed.length() - 1];
	}

	std::cout << "Part 2: " << real_password.str() << std::endl;
}


