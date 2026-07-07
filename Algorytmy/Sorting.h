#pragma once

import std;

class Sorting
{
private:
	size_t n;
	std::string name;
protected:
	double time;
	std::vector<size_t> data;
public:
	Sorting(size_t _n, std::string _name, double _time);
	virtual ~Sorting() = default;

	virtual auto sort() -> void = 0;
	virtual auto fill(size_t seed) -> void = 0;
	virtual auto print() const -> void {
		std::cout << getName() << ", ";
		std::cout << "Size: " << getSize() << ", ";
		std::cout << "Time: " << time << " s\n";
		if (getSize() <= 50)
		{
			std::cout << "Data: ";
			for (const auto& val : data)
			{
				std::cout << val << " ";
			}
			std::cout << "\n";
		}
		else
		{
			//std::cout << "Data: [Too large to display]\n";
		}
	}
	virtual auto clear() -> void = 0;

	[[nodiscard]] auto getName() const -> std::string { return name; };
	[[nodiscard]] auto getSize() const -> size_t { return n; };
	[[nodiscard]] auto getTime() const -> double { return time; };
	[[nodiscard]] auto getData() const -> const std::vector<size_t>& { return data; };
};

