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
	std::unordered_map<int, int> frequency;
	while (std::getline(stream, line))
	{
		int value;
		auto [ptr, ec] = std::from_chars(line.data(), line.data() + line.size(), value);
		if (ec == std::errc{})
		{
			frequency[value]++;
		}
	}

	auto loaded = std::chrono::high_resolution_clock::now();

	

	std::array<std::pair<int, int>, 3> topThree{};

	std::ranges::partial_sort_copy(frequency.begin(), frequency.end(), topThree.begin(), topThree.end(), [](const auto& a, const auto& b) {
		return a.second > b.second;
	});

	auto resultpt1 = std::accumulate(topThree.begin(), topThree.end(), 1, [](int acc, const auto& p) {
		return acc * p.first;
	});

	auto solved1 = std::chrono::high_resolution_clock::now();

	

	std::array<std::pair<int, int>, 3> bottomThree{};
	std::ranges::partial_sort_copy(frequency.begin(), frequency.end(), bottomThree.begin(), bottomThree.end(), [](const auto& a, const auto& b) {
		return a.second < b.second;
	});

	auto resultpt2 = std::accumulate(bottomThree.begin(), bottomThree.end(), 1, [](int acc, const auto& p) {
		return acc * p.first;
		});

	auto solved2 = std::chrono::high_resolution_clock::now();

	std::println("Part 1 Result: {}", resultpt1);
	std::println("Part 2 Result: {}", resultpt2);
	std::println("Loading time: {}, Solving time pt1: {}, Solving time pt2: {}, Total Solving Time: {}, Total time {}", 
		std::chrono::duration_cast<std::chrono::microseconds>(loaded - start),
		std::chrono::duration_cast<std::chrono::microseconds>(solved1 - loaded),
		std::chrono::duration_cast<std::chrono::microseconds>(solved2 - solved1),
		std::chrono::duration_cast<std::chrono::microseconds>(solved2 - loaded),
		std::chrono::duration_cast<std::chrono::microseconds>(solved2 - start));
}
