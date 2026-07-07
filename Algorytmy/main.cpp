import std;
import "Application.h";


auto main() -> int {

	Application app;

	app.addSorter(std::make_unique<Bubble_Sort>(10000, "Bubble Sort", 0.0));
	app.addSorter(std::make_unique<Insertion_Sort>(10000, "Insertion Sort", 0.0));
	app.addSorter(std::make_unique<Merge_Sort>(10000, "Merge Sort", 0.0));


	app.fillAlgorithms(42);
	app.sortAlgorithms();

	app.sortByTime();
	app.printAlgorithms();
	app.printLogs();
	

	return 0;
}