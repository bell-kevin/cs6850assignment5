#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <mutex>
#include <format>
#include <algorithm>
#include <chrono>

using std::istream;
using std::ifstream;
using std::vector;
using std::format;
using std::cout;
using std::thread;
using std::mutex;

template<typename... Args>
void println(const std::string_view fmt, Args&&... args) {
    cout << std::vformat(fmt, std::make_format_args(args...)) << '\n';
}

struct Item{
  int weight{ 0 };
  int value{ 0 };

   friend istream& operator>>(istream& in, Item& I){
      in >> I.weight >> I.value;
      return in;
   }
};

struct Task {
  int first{0};
  int second{0};
};

// Global data for worker threads
vector<Item> gItems;
int gCapacity{0};
Item gBest1; // best for optimization 1
Item gBest2; // best for optimization 2
mutex bestMutex;

// Data for optimization 1
unsigned int nextStart{0};
mutex startMutex;

// Data for optimization 2
vector<Task> gTasks;
unsigned int nextTask{0};
mutex taskMutex;

bool loadInput(const char* fileName);
void runOptimization1(unsigned int numThreads);
void runOptimization2(unsigned int numThreads);

bool loadInput(const char* fileName)
{
   ifstream infile(fileName);
   if (!infile) {
      return false;
   }
   infile >> gCapacity;
   gItems.clear();
   Item nextItem;
   while (infile >> nextItem) {
      gItems.push_back(nextItem);
   }
   return true;
}

void buildTasks()
{
   gTasks.clear();
   for (size_t i = 0; i < gItems.size(); ++i) {
      for (size_t j = i + 1; j < gItems.size(); ++j) {
         gTasks.push_back(Task{static_cast<int>(i), static_cast<int>(j)});
      }
   }
   nextTask = 0;
}

Item solve(const vector<Item>& items, Item best, int capacity, int offset){
   Item total = best;
   Item localBest;
   for (size_t i = offset; i<items.size(); i++){
      if (items[i].weight <= capacity){
         total.weight += items[i].weight;
         total.value += items[i].value;
		     localBest = total;
         localBest = solve(items, localBest, capacity-items[i].weight, i+1);
         if (localBest.value > best.value){
            best = localBest;
         }
         total.weight -= items[i].weight;
         total.value -= items[i].value;
      }
   }
   return best;
}

void workerOpt1()
{
   while (true) {
      unsigned int index;
      {
         std::scoped_lock lock(startMutex);
         if (nextStart >= gItems.size()) {
            return;
         }
         index = nextStart++;
      }

      if (gItems[index].weight > gCapacity) {
         continue;
      }

      Item current{gItems[index].weight, gItems[index].value};
      Item localBest = solve(gItems, current, gCapacity - current.weight, index + 1);
      {
         std::scoped_lock lock(bestMutex);
         if (localBest.value > gBest1.value) {
            gBest1 = localBest;
         }
      }
   }
}

void workerOpt2()
{
   while (true) {
      Task task;
      {
         std::scoped_lock lock(taskMutex);
         if (nextTask >= gTasks.size()) {
            return;
         }
         task = gTasks[nextTask++];
      }

      Item current;
      current.weight = gItems[task.first].weight + gItems[task.second].weight;
      current.value  = gItems[task.first].value  + gItems[task.second].value;

      if (current.weight > gCapacity) {
         continue;
      }

      Item localBest = solve(gItems, current, gCapacity - current.weight, task.second + 1);

      {
         std::scoped_lock lock(bestMutex);
         if (localBest.value > gBest2.value) {
            gBest2 = localBest;
         }
      }
   }
}

void runOptimization1(unsigned int numThreads)
{
   gBest1 = {};
   nextStart = 0;
   for (const auto& item : gItems) {
      if (item.weight <= gCapacity && item.value > gBest1.value) {
         gBest1 = item;
      }
   }

   unsigned int spawn = std::min(numThreads, static_cast<unsigned int>(gItems.size()));
   vector<thread> threads;
   auto start = std::chrono::high_resolution_clock::now();
   for (unsigned int i = 0; i < spawn; ++i) {
      threads.emplace_back(workerOpt1);
   }
   for (auto& t : threads) {
      t.join();
   }
   auto end = std::chrono::high_resolution_clock::now();
   std::chrono::duration<double, std::milli> elapsed = end - start;
   println("[Opt1] Optimal weight {} value {} in {:.2f} ms", gBest1.weight, gBest1.value, elapsed.count());
}

void runOptimization2(unsigned int numThreads)
{
   gBest2 = {};
   buildTasks();
   for (const auto& item : gItems) {
      if (item.weight <= gCapacity && item.value > gBest2.value) {
         gBest2 = item;
      }
   }

   unsigned int spawn = std::min(numThreads, static_cast<unsigned int>(gTasks.size()));
   vector<thread> threads;
   auto start = std::chrono::high_resolution_clock::now();
   for (unsigned int i = 0; i < spawn; ++i) {
      threads.emplace_back(workerOpt2);
   }
   for (auto& t : threads) {
      t.join();
   }
   auto end = std::chrono::high_resolution_clock::now();
   std::chrono::duration<double, std::milli> elapsed = end - start;
   println("[Opt2] Optimal weight {} value {} in {:.2f} ms", gBest2.weight, gBest2.value, elapsed.count());
}

int main(int argc, char* argv[]){
  if (argc != 3){
    println("Usage: assign1 input_file max_threads");
    return 1;
  }

  if (!loadInput(argv[1])) {
    println("Could not open {}", argv[1]);
    return 1;
  }

  unsigned int numThreads = std::stoul(argv[2]);
  if (numThreads == 0) {
    println("Number of threads must be > 0");
    return 1;
  }

  println("Processing {} with {} item(s)", argv[1], gItems.size());
  runOptimization1(numThreads);
  runOptimization2(numThreads);

  return 0;
}
