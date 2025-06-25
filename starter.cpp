#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <mutex>
#include <format>
#include <algorithm>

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
Item gBest;
mutex bestMutex;
vector<Task> gTasks;
unsigned int nextTask{0};
mutex taskMutex;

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

void worker()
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
         if (localBest.value > gBest.value) {
            gBest = localBest;
         }
      }
   }
}

int main(int argc, char* argv[]){

  if (argc < 3){
    println("Usage: assign1 input_file max_threads");
    return 1;
  }

  ifstream infile(argv[1]);
  if (!infile){
    println("Could not open {}", argv[1]);
    return 1;
  }

  infile >> gCapacity;
  gItems.clear();
  Item nextItem;
  while (infile >> nextItem){
    gItems.push_back(nextItem);
  }

  buildTasks();

  // Best single item initialization
  for (const auto& item : gItems) {
    if (item.weight <= gCapacity && item.value > gBest.value) {
      gBest = item;
    }
  }

  unsigned int numThreads = std::stoul(argv[2]);
  if (numThreads == 0) {
    println("Number of threads must be > 0");
    return 1;
  }

  println("Number of Items: {}", gItems.size());
  println("Using {} thread(s)", numThreads);

  unsigned int spawn = std::min(numThreads, static_cast<unsigned int>(gTasks.size()));
  vector<thread> threads;
  for (unsigned int i = 0; i < spawn; ++i){
    threads.emplace_back(worker);
  }

  for (auto& t : threads){
    t.join();
  }

  println("Optimal weight {} value {}", gBest.weight, gBest.value);
}
