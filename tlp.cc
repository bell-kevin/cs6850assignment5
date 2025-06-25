// Compile with g++ -std=c++23 -O3 tlp.cc -o tlp.x -lpthread
#include <format>
#include <iostream>
#include <sstream>
#include <vector>
#include <random>
#include <thread>
#include <mutex>

using std::format;
using std::cout;
using std::vector;
using std::thread;
using std::mutex;

template<typename... Args>
void println(const std::string_view fmt, Args&&... args) {
    cout << std::vformat(fmt, std::make_format_args(args...)) << '\n';
}

mutex theMutex; // A shared resource to make code run by no more than 1 thread at a time
unsigned int numThreads{ 4 };
unsigned int currentWorkUnit{ 0 };
unsigned int numWorkUnits{ 1000 };
unsigned int count{ 0 };

const int N = 1'000'000'000; // 1 billion
int8_t *arr{nullptr};

void createArray() {
  arr = new int8_t[N];
  if (!arr) {
    println("Error allocating memory for array");
    exit(1);
  }
}

void loadRandomNumbers() {
  std::random_device rd;
  std::mt19937 gen(rd());
  std::uniform_int_distribution<unsigned int> distrib(0, 9);
  for (unsigned int i = 0; i < N; ++i) {
    arr[i] = distrib(gen);
  }
}

void reclaimArray() {
  delete[] arr;
}

void doWork(int i)
{
  std::ostringstream os;
  os << std::this_thread::get_id();
  println("Child thread assigned name {} with id #{}", i, os.str());
  int localCount{ 0 };
  int localWorkUnit{ 0 };
  while (true) {
    // Get the ticket and increment the ticket
    {
      std::scoped_lock lock(theMutex);
      localWorkUnit = currentWorkUnit;
      currentWorkUnit++;
      // The lock is released here when going out of scope (RAII)
    }
    if (localWorkUnit >= numWorkUnits) {
      break;
    }
    // If we got here, we have a good ticket and only we have this ticket
    for (unsigned int currIndex = localWorkUnit * (N / numWorkUnits);
      currIndex < (localWorkUnit + 1) * (N / numWorkUnits);
      currIndex++) {
      if (arr[currIndex] == 6) {
        localCount++;  // critical region of code
      }
    }

  }

  {
    // Another RAII mutex lock to protect the shared resource
    std::scoped_lock lock(theMutex);
    count += localCount;
  }

}

int main(int argc, char* argv[])
{
  if (argc > 1) {
    numThreads = std::stoul(argv[1]);
  } else {
    println("Usage: tlp.x [num_threads] - defaulting to {} thread(s)", numThreads);
  }
  println("Launching with {} threads", numThreads);
  createArray();
  println("Loading random numbers");
  loadRandomNumbers();
  println("Counting sixes");

  auto t1 = std::chrono::high_resolution_clock::now();

  // create threads
  vector<thread> threads;
  for (size_t i = 0; i < numThreads; ++i) {
      threads.emplace_back(thread(doWork, i));
  }

  // The main thread continues and doesn't wait for the children it created
  std::ostringstream main_os;
  main_os << std::this_thread::get_id();
  println("This main thread moved on: #{}", main_os.str());

  // The main thread now waits for each child thread to finish one-by-one
  for (auto &t : threads) {
      t.join();
  }

  auto t2 = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double, std::milli> fp_ms = t2 - t1;
  println("Count completed in {:.2f} milliseconds", fp_ms.count());
  println("Counted {} sixes", count);

  reclaimArray();

  return 0;
}
