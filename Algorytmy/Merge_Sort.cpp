#include "Merge_Sort.h"


auto Merge_Sort::sort() -> void
{
	auto start = std::chrono::high_resolution_clock::now();

	mergeSort(0, getSize() - 1);

	auto end = std::chrono::high_resolution_clock::now();
	time = std::chrono::duration<double, std::milli>(end - start).count() / 1000.0;
}


auto Merge_Sort::fill(size_t seed) -> void
{
	std::mt19937 gen(static_cast<unsigned int>(seed));
	std::uniform_int_distribution<size_t> dist(0, getSize() - 1);
	for (size_t i = 0; i < getSize(); i++)
	{
		data[i] = dist(gen);
	}
}


auto Merge_Sort::print() const -> void
{
	Sorting::print();
}

auto Merge_Sort::clear() -> void
{
	data.clear();
}


auto Merge_Sort::merge(size_t left, size_t mid, size_t right) -> void {

	size_t n1 = mid - left + 1;
	size_t n2 = right - mid;

	std::vector<size_t> L(n1 + 1);
	std::vector<size_t> R(n2 + 1);

	for (size_t i = 0; i < n1; ++i)
		L[i] = data[left + i];

	for (size_t j = 0; j < n2; ++j)
		R[j] = data[mid + 1 + j];

	L[n1] = std::numeric_limits<size_t>::max();
	R[n2] = std::numeric_limits<size_t>::max();

	size_t i = 0;	
	size_t j = 0;
	for (auto k = left; k <= right; k++) {
		if (L[i] <= R[j]) {
			data[k] = L[i];
			i++;
		}
		else {
			data[k] = R[j];
			j++;
		}
	}
}

auto Merge_Sort::mergeSort(size_t left, size_t right) -> void {
	if (left < right) {
		size_t mid = left + (right - left) / 2;
		Merge_Sort::mergeSort(left, mid);
		Merge_Sort::mergeSort(mid + 1, right);
		Merge_Sort::merge(left, mid, right);
	}
}