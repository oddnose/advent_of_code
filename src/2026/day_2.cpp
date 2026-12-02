#include "day_2.hpp"
#include <cstdint>
#include <iostream>
#include <map>

void solve_202602(std::string input) {
	std::map<char, uint8_t> char_pos;
	char_pos['r'] = 0;
	char_pos['o'] = 1;
	char_pos['y'] = 2;
	char_pos['g'] = 3;
	char_pos['b'] = 4;
	char_pos['v'] = 5;

	uint32_t steps = 0;
	uint8_t word_pos = 0;

	uint32_t instr_count[6] = {0, 0, 0, 0, 0, 0};

	for (char instruction : input) {
		if (!char_pos.contains(instruction)) { // ignore whitespace and other unwanted characters
			continue;
		}
		if (char_pos[instruction] <= word_pos) {
			steps += 6 - word_pos;
			word_pos = 0;
		}
		steps += char_pos[instruction] - word_pos;

		word_pos = char_pos[instruction];

		// Populate instr_count to find optimal distance later
		instr_count[char_pos[instruction]]++;
	}

	std::string optimal_instructions;
	for (int i = 0; i < instr_count[0]; i++) { optimal_instructions += 'r'; }
	for (int i = 0; i < instr_count[5]; i++) { optimal_instructions += 'v'; }
	for (int i = 0; i < instr_count[4]; i++) { optimal_instructions += 'b'; }
	for (int i = 0; i < instr_count[3]; i++) { optimal_instructions += 'g'; }
	for (int i = 0; i < instr_count[2]; i++) { optimal_instructions += 'y'; }
	for (int i = 0; i < instr_count[1]; i++) { optimal_instructions += 'o'; }

	uint32_t optimal_steps = 0;
	word_pos = 0;

	for (char instruction : optimal_instructions) {
		if (char_pos[instruction] <= word_pos) {
			optimal_steps += 6 - word_pos;
			word_pos = 0;
		}
		optimal_steps += char_pos[instruction] - word_pos;

		word_pos = char_pos[instruction];
	}

	std::cout << "Part 1: " << steps << std::endl;
	std::cout << "Part 2: " << optimal_steps << std::endl;
}


