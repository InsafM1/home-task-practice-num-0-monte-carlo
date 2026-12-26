#include <vector>
#include <future>
#include <cmath>
#include <random>
#include <iostream>
#include <thread>

namespace muhamadiarov {

  const std::size_t initial_seed = 1000;

  bool isInside(const double x, const double y, const double r) {
    return std::sqrt(x * x + y * y) <= r;
  }
  
  std::size_t calc(const double r, const std::size_t tests, const std::size_t seed) {
    std::default_random_engine gen(seed);
    std::uniform_real_distribution< double > dist_x(0.0, r);
    std::uniform_real_distribution< double > dist_y(0.0, r);
    std::size_t result = 0;
    for (std::size_t i = 0; i < tests; ++i) {
      const double x = dist_x(gen);
      const double y = dist_y(gen);
      if (isInside(x, y, r)) {
        ++result;
      }
    }

    return result;
  }

  double area(const double r, const std::size_t threads, const std::size_t tests) {
    std::vector<std::future<std::size_t>> futures;
    const std::size_t count_of_tests_for_threads = tests / threads;
    const std::size_t remaining = tests % threads;
    std::size_t seed_for_thread = initial_seed;
    for (std::size_t i = 0; i < threads; ++i) {
      if (i != threads - 1) {
        futures.push_back(std::async(std::launch::async, calc, r, count_of_tests_for_threads, seed_for_thread + 100));
      }
      else {
        futures.push_back(std::async(std::launch::async, calc, r, count_of_tests_for_threads + remaining, seed_for_thread + 100));
      }
    }

    std::size_t count_of_points = 0;
    for (std::size_t i = 0; i < threads; ++i) {
      count_of_points += futures[i].get();
    }

    return r * r * 4 * count_of_points / tests;
  }

}

int main(int argc, char* argv[]) {
  if (argc != 3) {
    std::cerr << "insufficient number of arguments\n";
    return 1;
  }

  if (argv[1][0] == '-' || argv[2][0] == '-') {
    std::cerr << "arguments must be non-negative numbers\n";
    return 1;
  }

  std::size_t cores = std::thread::hardware_concurrency();
  if (cores == 0) {
    cores = 1;
  }

  double result = muhamadiarov::area(static_cast<double>(std::stoi(argv[1])), cores, std::stoull(argv[2]));
  std::cout << result << '\n';

  return 0;
}
