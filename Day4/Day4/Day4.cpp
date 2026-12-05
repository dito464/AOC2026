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
#include <optional>

enum class colours: char
{
	red = 'r',
	orange = 'o',
	yellow = 'y',
	green = 'g',
	blue = 'b',
	violet = 'v',
	any = '?'
};

colours char_to_colour(char c)
{
	switch (c)
	{
	case 'r': return colours::red;
	case 'o': return colours::orange;
	case 'y': return colours::yellow;
	case 'g': return colours::green;
	case 'b': return colours::blue;
	case 'v': return colours::violet;
	default: return colours::any;
	}
}

const std::vector<colours> default_possibilities = { colours::red, colours::orange, colours::yellow, colours::green, colours::blue, colours::violet };

size_t get_min_length(const std::string& line)
{
	int min_length = 1;
	for (int test_length = 1; test_length <= line.size(); ++test_length)
	{
		if (test_length == line.size())
		{
			min_length = test_length;
			break;
		}

		std::vector<std::vector<colours>> possibilities(test_length, default_possibilities);

		size_t loc = 0;
		bool parse_failed = false;
		for (auto character : line)
		{
			colours colour = char_to_colour(character);
			if (colour == colours::any)
			{
				++loc;
				loc %= test_length;
				continue;
			}

			if (std::ranges::find(possibilities[loc], colour) == possibilities[loc].end())
			{
				parse_failed = true;
				break;
			}
			else
			{
				if (possibilities[loc].size() > 1)
				{
					possibilities[loc] = { colour };
				}
				++loc;
				loc %= test_length;
			}

		}

		if (!parse_failed)
		{
			min_length = test_length;
			break;
		}
	}

	return min_length;
}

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
	
	std::vector<std::string> lines;
	std::string bigline;
	{
		std::string line;
		while (std::getline(stream, line))
		{
			bigline += line;
			lines.push_back(std::move(line));
		}
	}

	auto parsing = std::chrono::high_resolution_clock::now();
	
	size_t total_length = 0;

	for (auto& line : lines)
	{
		total_length += get_min_length(line);
		
	}
	auto pt1 = std::chrono::high_resolution_clock::now();

	size_t bigline_length = get_min_length(bigline);

	auto pt2 = std::chrono::high_resolution_clock::now();

	std::println("Total length: {}", total_length);
	std::println("Big line min length: {}", bigline_length);
	std::println("Parsing time: {}, Part 1 time {}, Part 2 time: {}",
		std::chrono::duration_cast<std::chrono::milliseconds>(parsing - start),
		std::chrono::duration_cast<std::chrono::milliseconds>(pt1 - parsing),
		std::chrono::duration_cast<std::chrono::milliseconds>(pt2 - pt1));
}