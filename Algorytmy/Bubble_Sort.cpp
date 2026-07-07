#include "Bubble_Sort.h"

auto Bubble_Sort::sort() -> void
{
	auto start = std::chrono::high_resolution_clock::now();

	bubbleSort();

	auto end = std::chrono::high_resolution_clock::now();
	time = std::chrono::duration<double, std::milli>(end - start).count() / 1000.0;
}


auto Bubble_Sort::fill(size_t seed) -> void
{
	std::mt19937 gen(static_cast<unsigned int>(seed));
	std::uniform_int_distribution<size_t> dist(0, getSize() - 1);
	for (size_t i = 0; i < getSize(); i++)
	{
		data[i] = dist(gen);
	}
}


auto Bubble_Sort::print() const -> void
{
	Sorting::print();
}

auto Bubble_Sort::clear() -> void
{
	data.clear();
}

auto Bubble_Sort::bubbleSort() -> void
{
	for (size_t i = 0; i < getSize() - 1; i++)
	{
		for (size_t j = 0; j < getSize() - i - 1; j++)
		{
			if (data[j] > data[j + 1])
			{
				std::swap(data[j], data[j + 1]);
			}
		}
	}
}