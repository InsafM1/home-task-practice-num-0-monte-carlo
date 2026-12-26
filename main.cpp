#include <vector>
#include <future>
#include <cmath>
#include <random>
#include <iostream>
#include <thread>
#include <cstring>

namespace muhamadiarov {

  const std::size_t initial_seed = 1000;

  bool isInside(const double x, const double y, const double r) {
    return x * x + y * y <= r * r;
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
        futures.push_back(std::async(std::launch::async, calc, r, count_of_tests_for_threads, seed_for_thread));
      }
      else {
        futures.push_back(std::async(std::launch::async, calc, r, count_of_tests_for_threads + remaining, seed_for_thread));
      }

      seed_for_thread += 1000;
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

  double r = 0.0;
  std::size_t tests = 0;

  try {
    std::size_t pos_r = 0;
    r = std::stod(argv[1], &pos_r);
    if (pos_r != std::strlen(argv[1])) {
      std::cerr << "invalid radius: " << argv[1] << '\n';
      return 1;
    }

    std::size_t pos_t = 0;
    tests = std::stoull(argv[2], &pos_t);
    if (pos_t != std::strlen(argv[2])) {
      std::cerr << "invalid tests count: '" << argv[2] << "'\n";
      return 1;
    }
  }
  catch (const std::invalid_argument& e) {
    std::cerr << "arguments must be numbers: " << e.what() << '\n';
    return 1;
  }
  catch (const std::out_of_range& e) {
    std::cerr << "argument out of range: " << e.what() << '\n';
    return 1;
  }

  if (r < 0.0) {
    std::cerr << "radius must be non-negative\n";
    return 1;
  }

  if (tests == 0) {
    std::cerr << "tests count must be positive\n";
    return 1;
  }

  std::size_t cores = std::thread::hardware_concurrency();
  if (cores == 0) {
    cores = 1;
  }

  double result = muhamadiarov::area(r, cores, tests);
  std::cout << result << '\n';

  return 0;
}
