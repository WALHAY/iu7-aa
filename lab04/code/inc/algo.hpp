#pragma once

#include "graph.hpp"
#include <list>

std::vector<std::list<size_t>> findAllPaths(Graph &graph, size_t start,
                                            size_t end, size_t maxSteps);
