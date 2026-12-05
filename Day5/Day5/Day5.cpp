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
#include <set>
#include <functional>

size_t append(size_t current, size_t input)
{
	if (current == 0)
	{
		return input;
	}

	return current * 10 + input;
}

size_t multiply(size_t current, size_t input)
{
	return current * input;
}

size_t divide(size_t current, size_t input)
{
	return current / input;
}

size_t replace(size_t current, size_t input_from, size_t input_to)
{
	auto strcurrent = std::format("{}", current);
	int currentnum = 0;
	for (auto& num : strcurrent)
	{
		if (static_cast<size_t>(num - '0') == input_from)
		{
			num = static_cast<char>(input_to + '0');
		}
	}

	return std::strtoull(strcurrent.c_str(), nullptr, 10);
}

size_t to_oct(size_t current)
{
	return std::strtoull((std::format("{:o}", current)).c_str(), nullptr, 10);
}

size_t bksp(size_t current)
{
	return current / 10;
}

int main()
{
	auto start = std::chrono::high_resolution_clock::now();
	std::set<size_t> possibilites {0};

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

	auto function_views = std::ranges::views::split(line, ' ')
		| std::ranges::views::transform([](auto&& rng) { return std::string_view(&*rng.begin() + 1, std::ranges::distance(rng) - 2); })
		| std::ranges::to<std::vector<std::string_view>>();
	
	auto parsing = std::chrono::high_resolution_clock::now();

	for (auto step = 0; step < 3; ++step)
	{
		std::set<size_t> newpossibilites;
		for (auto possibility : possibilites) 
		{
			newpossibilites.insert(possibility);
			std::ranges::for_each(function_views, [&newpossibilites, possibility](std::string_view input)
				{
					if (input.size() == 1)
					{
						newpossibilites.insert(append(possibility, input[0] - '0'));
					}
					else if (input[0] == '/')
					{
						newpossibilites.insert(divide(possibility, input[1] - '0'));
					}
					else if (input[0] == '*')
					{
						newpossibilites.insert(multiply(possibility, input[1] - '0'));
					}
					else if (input == "oct")
					{
						newpossibilites.insert(to_oct(possibility));
					}
					else if (input == "bksp")
					{
						newpossibilites.insert(bksp(possibility));
					}
					else
					{
						newpossibilites.insert(replace(possibility, input[0] - '0', input.back() - '0'));
					}
				}
			);
		}
		possibilites = newpossibilites;
	}
	
	size_t totalpt1 = 0;
	for (auto possibility : possibilites)
	{
		totalpt1 += possibility;
	}

	auto pt1 = std::chrono::high_resolution_clock::now();
	

	possibilites = {0};
	size_t prevSize;

	do
	{
		prevSize = possibilites.size();
		std::set<size_t> newpossibilites;

		for (auto possibility : possibilites)
		{
			newpossibilites.insert(possibility);
			std::ranges::for_each(function_views, [&newpossibilites, possibility](std::string_view input)
				{
					size_t new_possibility;
					if (input.size() == 1)
					{
						new_possibility = append(possibility, input[0] - '0');
					}
					else if (input[0] == '/')
					{
						new_possibility = divide(possibility, input[1] - '0');
					}
					else if (input[0] == '*')
					{
						new_possibility = multiply(possibility, input[1] - '0');
					}
					else if (input == "oct")
					{
						new_possibility = to_oct(possibility);
					}
					else if (input == "bksp")
					{
						new_possibility = bksp(possibility);
					}
					else
					{
						new_possibility = replace(possibility, input[0] - '0', input.back() - '0');
					}

					if (new_possibility < 10000)
					{
						newpossibilites.insert(new_possibility);
					}
				}
			);
		}
		possibilites = newpossibilites;
	} while (possibilites.size() != prevSize);

	size_t totalpt2 = 0;
	for (auto possibility : possibilites)
	{
		totalpt2 += possibility;
	}

	auto pt2 = std::chrono::high_resolution_clock::now();

	std::println("Total Part 1: {}", totalpt1);
	std::println("Total Part 2: {}", totalpt2);
	std::println("Parsing Time: {}, Pt1 Time: {}, Pt2Time: {}",
		std::chrono::duration_cast<std::chrono::microseconds>(parsing - start),
		std::chrono::duration_cast<std::chrono::microseconds>(pt1 - parsing),
		std::chrono::duration_cast<std::chrono::microseconds>(pt2 - pt1));

	/*for (auto step = 0; step < 3; ++step)
	{
		std::set<size_t> newpossibilites;
		for (auto input = 0; input < 10; ++input)
		{
			for (auto& possibility : possibilites)
			{
				newpossibilites.insert(append(possibility, input));
				newpossibilites.insert(multiply(possibility, input));
				if (input != 0)
				{
					newpossibilites.insert(divide(possibility, input));
				}
				for (auto replaceinput = 0; replaceinput < 10; ++replaceinput)
				{
					newpossibilites.insert(replace(possibility, input, replaceinput));
				}
				newpossibilites.insert(to_oct(possibility));
				newpossibilites.insert(bksp(possibility));
			}
			
		}
		possibilites = newpossibilites;
	}*/

	

	
}