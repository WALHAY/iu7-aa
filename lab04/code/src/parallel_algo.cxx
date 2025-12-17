#include "../inc/parallel_algo.hpp"
#include <algorithm>
#include <atomic>
#include <condition_variable>
#include <deque>
#include <functional>
#include <mutex>
#include <thread>
#include <vector>

struct Task {
  size_t start;
  std::vector<size_t> path;
};

void workerThread(Graph &graph, size_t end, std::deque<Task> &tasks,
                  std::vector<std::vector<size_t>> &results,
                  std::mutex &taskMutex, std::mutex &resultMutex,
                  std::condition_variable &taskCV,
                  std::atomic_size_t &activeThreads, size_t maxSteps);

std::vector<std::vector<size_t>> dispatchFindPaths(Graph &graph, size_t start,
                                                   size_t end, size_t maxSteps,
                                                   size_t threadCount) {

  std::deque<Task> tasks;
  std::vector<std::vector<size_t>> results;
  std::mutex taskMutex, resultMutex;
  std::condition_variable workerTaskCV;
  std::atomic_size_t activeThreads = 0;

  tasks.emplace_back(Task{start, {}});

  std::vector<std::thread> workers;

  for (size_t i = 0; i < threadCount; ++i) {
    workers.emplace_back(workerThread, std::ref(graph), end, std::ref(tasks),
                         std::ref(results), std::ref(taskMutex),
                         std::ref(resultMutex), std::ref(workerTaskCV),
                         std::ref(activeThreads), maxSteps);
  }

  for (auto &worker : workers) {
    worker.join();
  }

  return results;
}

void workerThread(Graph &graph, size_t end, std::deque<Task> &tasks,
                  std::vector<std::vector<size_t>> &results,
                  std::mutex &taskMutex, std::mutex &resultMutex,
                  std::condition_variable &taskCV,
                  std::atomic_size_t &activeThreads, size_t maxSteps) {

  activeThreads++;

  while (true) {
    Task task;

    {
      std::unique_lock<std::mutex> lock(taskMutex);

      if (tasks.empty()) {
        activeThreads--;
        if (activeThreads == 0) {
          taskCV.notify_all();
          return;
        } else {
          taskCV.wait(lock,
                      [&]() { return !tasks.empty() || activeThreads == 0; });

          if (tasks.empty() && activeThreads == 0) {
            return;
          }

          activeThreads++;
        }
      }

      if (!tasks.empty()) {
        task = std::move(tasks.front());
        tasks.pop_front();
      } else {
        continue;
      }
    }

    std::vector<size_t> currentPath = task.path;
    size_t currentNode = task.start;

    currentPath.push_back(currentNode);

    if (currentNode == end) {
      std::lock_guard<std::mutex> lock(resultMutex);
      results.push_back(std::move(currentPath));
      continue;
    }

    if (currentPath.size() >= maxSteps) {
      continue;
    }

    auto neighbours = graph.getMoves(currentNode);
    if (neighbours.empty()) {
      continue;
    }

    std::vector<Task> newTasks;
    for (size_t node : neighbours) {
      if (std::find(currentPath.begin(), currentPath.end(), node) !=
          currentPath.end())
        continue;

      newTasks.push_back(Task{node, currentPath});
    }

    if (!newTasks.empty()) {
      std::lock_guard<std::mutex> lock(taskMutex);
      tasks.insert(tasks.begin(), newTasks.begin(), newTasks.end());
      taskCV.notify_all();
    }
  }
}
