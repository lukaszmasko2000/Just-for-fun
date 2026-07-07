#pragma once
#include "Sorting.h"
class Merge_Sort :
    public Sorting
{

public:
	Merge_Sort(size_t _n, std::string _name, double _time) : Sorting(_n, _name, _time) {
		data.resize(_n);
		std::iota(data.begin(), data.end(), 0);
	};
	Merge_Sort() : Sorting(0, "MergeSort", 0.0) {};

	auto sort() -> void override;
	auto fill(size_t seed) -> void override;
	auto print() const -> void override;
	auto clear() -> void override;


	auto merge(size_t left, size_t mid, size_t right) -> void;
	auto mergeSort(size_t left, size_t right) -> void;

};

