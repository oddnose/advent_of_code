#include "day_6.hpp"
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <map>
#include <ranges>
#include <set>
#include <sstream>
#include <vector>

// Would probably be cleaner with a recursive backtrace solution or similar, but instead I went with a non-recursive
// solution where we start from an edge lamp, and loop through all connected lamps to find the one connected to the
// right. 
std::vector<uint16_t> build_row(uint16_t start_lamp, std::map<uint16_t, std::set<uint16_t>> connections, std::vector<uint16_t> prev_row, uint16_t row_size) {
	std::vector<uint16_t> row;
	row.push_back(start_lamp);

	std::set<uint16_t> c = connections[start_lamp];

	bool end = false;
	uint16_t last_lamp = start_lamp;
	while (!end) {
		std::set<uint16_t> c = connections[last_lamp];

		for (uint16_t lamp : c) {
			if (row.size() > 1 && row.at(row.size() - 2) == lamp) {
				continue;
			}
			if (prev_row.size() == 0 && connections[lamp].size() > 3) {
				continue;
			}
			if (std::count(prev_row.begin(), prev_row.end(), lamp) > 0)  {
				continue;
			}
			if (prev_row.size() > 0 && !connections[lamp].contains(prev_row.at(row.size()))) {
				continue;
			}

			row.push_back(lamp);
			last_lamp = lamp;
			if (row.size() == row_size) {
				end = true;
			}
			break;
		}
	}

	return row;
}

std::vector<std::vector<uint16_t>> rotate_grid_90_right(std::vector<std::vector<uint16_t>> grid) {

	std::vector<std::vector<uint16_t>> rotated = grid;

	// transform
	for (int i = 0; i < grid.size(); i++) {
		for (int j = 0; j < grid.at(i).size(); j++) {
			rotated.at(j).at(i) = grid.at(i).at(j);
		}
	}

	// reverse
	for (auto& r : rotated) {
		std::reverse(r.begin(), r.end());
	}
	
	return rotated;
}

std::vector<std::vector<uint16_t>> flip_grid(std::vector<std::vector<uint16_t>> grid) {
	std::vector<std::vector<uint16_t>> rotated = grid;

	// reverse
	for (auto& r : rotated) {
		std::reverse(r.begin(), r.end());
	}

	return rotated;
}

std::map<uint16_t, std::pair<uint16_t, uint16_t>> make_coord_map(std::vector<std::vector<uint16_t>> grid) {
	std::map<uint16_t, std::pair<uint16_t, uint16_t>> coord_map;
	for (int i = 0; i < grid.size(); i++) {
		for (int j = 0; j < grid.at(i).size(); j++) {
			coord_map[grid[i][j]] = {i, j};
		}
	}
	return coord_map;
}

void solve_202606(std::string input) {

	std::map<uint16_t, std::set<uint16_t>> connections;

	std::stringstream ss = std::stringstream(input);
	for (std::string line; std::getline(ss, line, '\n');) {
		std::stringstream line_ss = std::stringstream(line);
		std::string node_s;
		std::getline(line_ss, node_s, '-');
		uint16_t node = std::atoi(node_s.c_str());

		std::string connected_s;
		std::getline(line_ss, connected_s, '-');

		std::stringstream connected_ss = std::stringstream(connected_s);
		for (std::string connected_node_s; std::getline(connected_ss, connected_node_s, ',');) {
			uint16_t connected_node = std::atoi(connected_node_s.c_str());
			connections[node].insert(connected_node);
			connections[connected_node].insert(node);
		}
	}

	for (const auto& [key, val] : connections) {
		if (val.size() == 2) { // find a corner to start from
			uint16_t square_size = std::sqrt(connections.size());
			std::vector<std::vector<uint16_t>> grid;

			uint16_t start_lamp = key;
			std::vector<uint16_t> prev_row = {};
			for (int r = 0; r < square_size; r++) {
				std::vector row = build_row(start_lamp, connections, prev_row, square_size);
				grid.push_back(row);
				prev_row = row;

				for (uint16_t l : connections[start_lamp]) {
					if (l == row.at(1)) continue;
					if (r > 0 && l == grid[r - 1].at(0)) continue;
					start_lamp = l;
				}
			}

			uint16_t middle_index = square_size / 2;
			std::cout << "Part 1: " << grid[middle_index].at(middle_index) << std::endl;

			std::pair<uint16_t, uint16_t> light_1_coord = {47, 30};
			std::pair<uint16_t, uint16_t> light_2_coord = {29, 59};
			std::pair<uint16_t, uint16_t> light_3_coord = {56, 35};

			int actual_light_2_x_diff = light_1_coord.first - light_2_coord.first;
			int actual_light_2_y_diff = light_1_coord.second - light_2_coord.second;

			int actual_light_3_x_diff = light_1_coord.first - light_3_coord.first;
			int actual_light_3_y_diff = light_1_coord.second - light_3_coord.second;

			std::map<uint16_t, std::pair<uint16_t, uint16_t>> coord_map = make_coord_map(grid);

			// Measuring the distances between lights 1, 2 and 3 to see if the differences match the coordinates
			// provided above. If not, rotate the grid by 90 degrees. If we do a full rotation without matching,
			// we flip the grid and try again
			for (int j = 0; j < 2; j++) {
				for (int i = 0; i < 4; i++) {
					int light_2_x_diff = coord_map[1].first - coord_map[2].first;
					int light_2_y_diff = coord_map[1].second - coord_map[2].second;

					int light_3_x_diff = coord_map[1].first - coord_map[3].first;
					int light_3_y_diff = coord_map[1].second - coord_map[3].second;

					if (
						actual_light_2_x_diff == light_2_x_diff && 
						actual_light_2_y_diff == light_2_y_diff &&
						actual_light_3_x_diff == light_3_x_diff && 
						actual_light_3_y_diff == light_3_y_diff
					) {

						int light_2026_x_diff = coord_map[1].first - coord_map[2026].first;
						int light_2026_y_diff = coord_map[1].second - coord_map[2026].second;

						int light_2026_x = light_1_coord.first - light_2026_x_diff;
						int light_2026_y = light_1_coord.second - light_2026_y_diff;

						std::cout << "Part 2: " << light_2026_x << "," << light_2026_y << std::endl;
						return;
					}

					grid = rotate_grid_90_right(grid);
					coord_map = make_coord_map(grid);
				}
				grid = flip_grid(grid);
				coord_map = make_coord_map(grid);
			}
			std::cerr << "Failed to find any correct grid rotation" << std::endl;
			std::exit(1);
		}

	}
}


