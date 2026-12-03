#include "day_3.hpp"
#include <iostream>
#include <sstream>
#include <vector>

int find_squares(std::vector<std::string> forest, int row, int col) {
	int num_squares = 0;
	for (int i = col + 1; i < forest.at(0).size(); i++) {
		if (forest.at(row)[i] == '#') {
			int distance = i - col;

			if (
				row + distance < forest.size() && 
				forest.at(row + distance)[col] == '#' && // bottom left tree
				forest.at(row + distance)[i] == '#') // bottom right tree
			{
				num_squares++;
			}
		}
	}
	return num_squares;
}

int find_rhombuses(std::vector<std::string> forest, int row, int col) {
	int num_rhombuses = 0;
	for (int y = row + 1; y < forest.size(); y++) {
		for (int x = col + 1; x < forest.at(0).size(); x++) {
			if (forest.at(y)[x] == '#') {

				int x_distance = x - col;
				int y_distance = y - row;

				if (
					row + x_distance + y_distance < forest.size() && 
					col - y_distance >= 0 &&
					forest.at(row + x_distance)[col - y_distance] == '#' && // bottom left tree 
					forest.at(row + x_distance + y_distance)[col - y_distance + x_distance] == '#') // bottom right tree
				{
					num_rhombuses++;
				}
			}
		}
	}
	return num_rhombuses;
}

void solve_202603(std::string input) {

	std::stringstream ss = std::stringstream{input};
	std::vector<std::string> forest;

	for (std::string line; std::getline(ss, line, '\n');) {
		forest.push_back(line);
	}

	int num_squares = 0;
	int num_rhombuses = 0;

	for (int r = 0; r < forest.size(); r++) {
		for (int c = 0; c < forest.at(0).size(); c++) {
			if (forest.at(r)[c] == '#') {
				num_squares += find_squares(forest, r, c);
				num_rhombuses += find_rhombuses(forest, r, c);
			}
		}
	}

	std::cout << "Part 1: " << num_squares << std::endl;
	std::cout << "Part 2: " << num_squares + num_rhombuses << std::endl;
}
