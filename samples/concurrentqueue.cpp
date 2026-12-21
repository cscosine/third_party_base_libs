// concurrentqueue: values from two threads, taken by this one.

#include "Samples.hpp"

#include <moodycamel/concurrentqueue.h>

#include <iostream>
#include <thread>

bool samples::concurrentqueue() {
  moodycamel::ConcurrentQueue<int> queue;
  const auto produce = [&queue] {
    for (int value = 1; value <= 100; ++value) {
      queue.enqueue(value);
    }
  };
  std::thread first(produce);
  std::thread second(produce);
  first.join();
  second.join();

  int sum = 0;
  int value = 0;
  while (queue.try_dequeue(value)) {
    sum += value;
  }
  std::cout << "sum: " << sum << '\n';
  return sum == 2 * 5050;
}
