#pragma once
#include "Sorting.h"
class Bubble_Sort :
    public Sorting
{
public:
	Bubble_Sort(size_t _n, std::string _name, double _time) : Sorting(_n, _name, _time) {
		data.resize(_n);
		std::iota(data.begin(), data.end(), 0);
	};
	Bubble_Sort() : Sorting(0, "Bubble Sort", 0.0) {};

	auto sort() -> void override;
	auto fill(size_t seed) -> void override;
	auto print() const -> void override;
	auto clear() -> void override;

	auto bubbleSort() -> void;
};

