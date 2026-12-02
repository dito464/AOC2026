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

enum class colour : size_t
{
	red = 0,
	orange = 1,
	yellow = 2,
	green = 3,
	blue = 4,
	violet = 5
};

constexpr colour to_colour(char c)
{
	switch (c)
	{
	case 'r': return colour::red;
	case 'o': return colour::orange;
	case 'y': return colour::yellow;
	case 'g': return colour::green;
	case 'b': return colour::blue;
	case 'v': return colour::violet;
	default: throw "Invalid colour";
	}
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
	std::string line;
	std::getline(stream, line);

	auto loaded = std::chrono::high_resolution_clock::now();

	size_t total = 0;
	constexpr auto cycle_distance = 6ul;
	constexpr auto difference = [](const colour current, const colour next) -> size_t
		{
			if (current == next)
			{
				return cycle_distance;
			}

			if (current > next)
			{
				return cycle_distance - std::to_underlying(current) + std::to_underlying(next);
			}

			if (current < next)
			{
				return std::to_underlying(next) - std::to_underlying(current);
			}
			
		};

	colour current = colour::red;
	std::array<size_t, 6> counts{};
	for (const char c : line)
	{
		colour next = to_colour(c);
		counts[std::to_underlying(next)]++;
		total += difference(current, next);
		current = next;
	}

	auto pt1done = std::chrono::high_resolution_clock::now();

	constexpr auto next_best_colour = [](const colour current, const std::array<size_t, 6> counts) -> std::optional<size_t>
		{
			auto next = std::to_underlying(current) == 0 ? counts.size() - 1 : std::to_underlying(current) - 1;
			while (next != std::to_underlying(current))
			{
				if (counts[next] > 0)
				{
					return next;
				}

				next = next == 0 ? counts.size() - 1 : next - 1;
			}
			return std::nullopt;
		};

	current = colour::red;
	std::optional<size_t> next = std::to_underlying(colour::red);
	size_t total_longest = 0;
	do
	{
		if (current != static_cast<colour>(next.value()))
		{
			total_longest += difference(current, static_cast<colour>(next.value()));
			total_longest += cycle_distance * (counts[next.value()] - 1);
		}
		else
		{
			total_longest += cycle_distance * (counts[std::to_underlying(current)]);
		}
		current = static_cast<colour>(next.value());
		counts[std::to_underlying(current)] = 0;
		next = next_best_colour(current, counts);
	}
	while (next.has_value());
	
	auto pt2done = std::chrono::high_resolution_clock::now();

	std::println("Total: {}, Total (longest): {}", total, total_longest);
	std::println("Load time: {}, Part 1 time: {}, Part 2 time: {}",
		std::chrono::duration_cast<std::chrono::microseconds>(loaded - start),
		std::chrono::duration_cast<std::chrono::microseconds>(pt1done - loaded),
		std::chrono::duration_cast<std::chrono::microseconds>(pt2done - pt1done));
}