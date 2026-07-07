#pragma once

import "Sorting.h";
import "Insertion_Sort.h";
import "Merge_Sort.h";
import "Bubble_Sort.h";


class Application
{
private:
	std::vector<std::unique_ptr<Sorting>> sorters;
	struct Logs {
		std::vector<std::string> names;
		std::vector<double> times;
		auto addLog(const std::string& name) -> void {
			names.push_back(name);
		}
		auto printLogs() const -> void {
			std::ranges::for_each(names, [](const std::string& name) { std::cout << "[LOG]: " << name << "\n"; });
		}
	};

public:
	Application() = default;
	Application(const Application&) = delete;
	Application& operator=(const Application&) = delete;

	~Application() {
		std::cout << "Total time: " << accumulateTimes() << " s\n";
		std::cout << "Average time: " << averageTime() << " s\n";
	}

	mutable Logs logs;

	auto addSorter(std::unique_ptr<Sorting> sorter) -> void {
		sorters.push_back(std::move(sorter));
		logs.addLog("Add");
	}

	auto fillAlgorithms(size_t seed) -> void {
		std::ranges::for_each(sorters, [seed](std::unique_ptr<Sorting>& sorter) { sorter->fill(seed);});
		logs.addLog("Fill"); // Assuming fill time is negligible, you can modify this if needed
	}

	auto sortAlgorithms() -> void {
		std::ranges::for_each(sorters, [](std::unique_ptr<Sorting>& sorter) { sorter->sort(); });
		logs.addLog("Sort"); // Assuming sort time is negligible, you can modify this if needed
	}

	auto printAlgorithms() const -> void {
		std::ranges::for_each(sorters, [](const std::unique_ptr<Sorting>& sorter) { sorter->print(); });
		logs.addLog("Print"); // Assuming print time is negligible, you can modify this if needed
	}

	auto sortByTime() -> void {
		std::ranges::sort(sorters, [](const std::unique_ptr<Sorting>& a, const std::unique_ptr<Sorting>& b) { return a->getTime() < b->getTime(); });
		logs.addLog("Sort by Time");
	}

	auto sortByName() -> void {
		std::ranges::sort(sorters, [](const std::unique_ptr<Sorting>& a, const std::unique_ptr<Sorting>& b) { return a->getName() < b->getName(); });
		logs.addLog("Sort by Name");
	}

	auto clearAlgorithms() -> void {
		std::ranges::for_each(sorters, [](std::unique_ptr<Sorting>& sorter) { sorter->clear(); });
		logs.addLog("Clear"); // Assuming clear time is negligible, you can modify this if needed
	}

	auto accumulateTimes() const -> double {
		return std::ranges::fold_left(
			sorters,
			0.0,
			std::bind(
				std::plus<double>(),
				std::placeholders::_1,
				std::bind([](const std::unique_ptr<Sorting>& sorter) { return sorter->getTime(); }, std::placeholders::_2)
			)
		);
		
	}

	auto averageTime() const -> double {
		if (sorters.empty()) {
			return 0.0;
		}
		return accumulateTimes() / static_cast<double>(sorters.size());	
	}

	auto averageTimeByName(const std::string& name) const -> double {
		auto filteredSorters = std::views::filter(sorters, [&name](const std::unique_ptr<Sorting>& sorter) { return sorter->getName() == name; });
		auto count = std::ranges::distance(filteredSorters);
		if (count == 0) {
			return 0.0;
		}
		double totalTime = std::ranges::fold_left(
			filteredSorters,
			0.0,
			std::bind(
				std::plus<double>(),
				std::placeholders::_1,
				std::bind([](const std::unique_ptr<Sorting>& sorter) { return sorter->getTime(); }, std::placeholders::_2)
			)
		);
		return totalTime / static_cast<double>(count);
	}


	auto accumulateTimesByName(const std::string& name) const -> double {
		auto filteredSorters = std::views::filter(sorters, [&name](const std::unique_ptr<Sorting>& sorter) { return sorter->getName() == name; });
		logs.addLog("Accumulate Times by Name"); // Assuming accumulate time is negligible, you can modify this if needed
		return std::ranges::fold_left(
			filteredSorters,
			0.0,
			std::bind(	
				std::plus<double>(),
				std::placeholders::_1,
				std::bind([](const std::unique_ptr<Sorting>& sorter) { return sorter->getTime(); }, std::placeholders::_2)
			)
		);
	}

	auto printLogs() const -> void {
		std::cout << "Logs:\n";
		logs.printLogs();
	}

};

