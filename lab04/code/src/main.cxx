#include "algo.hpp"
#include "graph.hpp"
#include "measurements.hpp"
#include "parallel_algo.hpp"
#include <ctime>
#include <iostream>
#include <string>

// int main() {
// 	collectData();
// }

int main(void) { 
	std::string filename;

	std::cout << "Input filename: ";
	std::cin >> filename;
	std::cout << "\n";

	size_t start, end, ms;
	std::cout << "Input start, end and max steps: ";
	std::cin >> start >> end >> ms;
	std::cout << "\n";

	Graph graph(filename);

	auto t1 = clock();
	auto res1 = findAllPaths(graph, start, end, ms);
	auto t2 = clock();
	
	double time = 1000.0f * (t2 - t1) / CLOCKS_PER_SEC;
	std::cout << "Common: " << res1.size() << " paths\n";
	std::cout << "Time: " << time << " ms\n";

	size_t threads = 1;
	std::cout << "Enter threads: ";
	std::cin >> threads;
	std::cout << "\n";

	t1 = clock();
	auto res2 = dispatchFindPaths(graph, start, end, ms, threads);
	t2 = clock();

	time = 100.00f * (t2 - t1) / CLOCKS_PER_SEC;
	std::cout << "Parallel: " << res1.size() << " paths\n";
	std::cout << "Time: " << time << " ms\n";
}
