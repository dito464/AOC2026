#include <chrono>
#include <print>
#include <filesystem>
#include <fstream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <charconv>
#include <ranges>
#include <numeric>
#include <set>


int main()
{
	auto start = std::chrono::high_resolution_clock::now();
	const auto current_path = std::filesystem::current_path();
	const std::filesystem::path path = current_path / "input.txt";
	if (!std::filesystem::exists(path))
	{
		std::println("File not found! - current path: {}, file path: {}", current_path.string(), path.string());
		return 1;
	}

	auto&& stream = std::ifstream(path);
	std::string line;
	std::unordered_map<int, std::set<int>> trees;
	int row = 0;

	while (std::getline(stream, line)) 
	{
		int col = 0;
		for (const auto& c : line)
		{
			if (c == '#')
			{
				trees[row].insert(col);
			}
			++col;
		}
		++row;
	}

	int tree_count = 0;
	auto loaded = std::chrono::high_resolution_clock::now();
	for (const auto& [row, cols] : trees)
	{
		for (auto pos = cols.begin(); pos != cols.end() && std::next(pos) != cols.end(); ++pos)
		{
			for (auto pos2 = std::next(pos); pos2 != cols.end(); ++pos2)
			{
				auto y_top = row;
				auto x_left = *pos;
				auto x_right = *pos2;
				auto y_bottom = y_top + (x_right - x_left);
				if (trees.contains(y_bottom) && trees[y_bottom].contains(x_left) && trees[y_bottom].contains(x_right))
				{
					++tree_count;
				}
			}
		}
	}
	auto pt1solved = std::chrono::high_resolution_clock::now();
	int slanted_tree_count = 0;
	for (auto row1_pos = trees.begin(); row1_pos != trees.end() && std::next(row1_pos) != trees.end(); ++row1_pos)
	{
		for (auto row2_pos = std::next(row1_pos); row2_pos != trees.end(); ++row2_pos)
		{
			auto cols1 = row1_pos->second;
			auto cols2 = row2_pos->second;
			for (auto pos = cols1.begin(); pos != cols1.end(); ++pos)
			{
				for (auto pos2 = cols2.begin(); pos2 != cols2.end(); ++pos2)
				{
					auto x1 = *pos;
					auto y1 = row1_pos->first;
					auto x2 = *pos2;
					auto y2 = row2_pos->first;
					if (x1 == x2)
					{
						continue;
					}

					auto x_diff = x2 - x1;
					auto y_diff = y2 - y1;
					auto y3 = 0;
					auto x3 = 0;
					auto y4 = 0;
					auto x4 = 0;

					if (x2 > x1)
					{
						y3 = y2 + x_diff;
						x3 = x2 - y_diff;
						y4 = y1 + x_diff;
						x4 = x1 - y_diff;

					}
					else //avoid double count
					{
						continue;
					}

					if (trees.contains(y3) && trees[y3].contains(x3) 
						&& trees.contains(y4) && trees[y4].contains(x4))
					{
						++slanted_tree_count;
					}
				}
			}
		}
	}
	auto pt2solved = std::chrono::high_resolution_clock::now();

	std::println("Tree count: {}", tree_count);
	std::println("Total tree count: {}", slanted_tree_count + tree_count);
	std::println("Time to load:{}, Time to solve pt1:{}, Time to solve pt2:{}",
		std::chrono::duration_cast<std::chrono::microseconds>(loaded - start),
		std::chrono::duration_cast<std::chrono::microseconds>(pt1solved - loaded),
		std::chrono::duration_cast<std::chrono::microseconds>(pt2solved - pt1solved));

}

