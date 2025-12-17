#include "aco.hpp"
#include "tsp.hpp"
#include <iostream>

int main(void) {
	Graph graph("./data/graph_10.dot");
	
	TSP tsp(graph);
	auto p = tsp.bonVoyage();

	float opt = p.distance;
	std::cout << "Лучший путь: " << opt << std::endl;

	for(size_t i = 1; i < 100; ++i) {
		ACO aco(graph, i, 1000);
		aco.setParameters(i, 0.1, 0.7);

		auto path = aco.solve();
		float dist = aco.getPathCost(path);
        float rel_err = (dist - opt) / opt * 100.0f;

        std::cout << i << ": "
                  << "путь = " << dist
                  << ", лучший путь = " << opt
                  << ", ошибка = " << rel_err << " %\n";
	}

    return 0;
}
