#include "Insertion_Sort.h"


auto Insertion_Sort::sort() -> void
{
	auto start = std::chrono::high_resolution_clock::now();

	insertionSort();
	
	auto end = std::chrono::high_resolution_clock::now();
	time = std::chrono::duration<double, std::milli>(end - start).count() / 1000.0;
}


auto Insertion_Sort::fill(size_t seed) -> void
{
	std::mt19937 gen(static_cast<unsigned int>(seed));
	std::uniform_int_distribution<size_t> dist(0, getSize() - 1);
	for (size_t i = 0; i < getSize(); i++)
	{
		data[i] = dist(gen);
	}
}


auto Insertion_Sort::print() const -> void
{
	Sorting::print();
}

auto Insertion_Sort::clear() -> void
{
	data.clear();
}

auto Insertion_Sort::insertionSort() -> void
{
	for (size_t i = 1; i < getSize(); i++)
	{
		size_t key = data[i];
		size_t j = i - 1;
		while (j < getSize() && data[j] > key)
		{
			data[j + 1] = data[j];
			j--;
		}
		data[j + 1] = key;
	}
}