#include <iostream>
#include <fstream>
#include <vector>
#include <thread>
#include <mutex>
#include <print>

using std::istream;
using std::ifstream;
using std::vector;
using std::print;
using std::println;
using std::thread;
using std::mutex;

struct Item{
  int weight{ 0 };
  int value{ 0 };

   friend istream& operator>>(istream& in, Item& I){
      in >> I.weight >> I.value;
      return in;
   }
};

// Global data for worker threads
vector<Item> gItems;
int gCapacity{0};
Item gBest;
mutex bestMutex;
unsigned int nextIndex{0};
mutex indexMutex;

Item solve(const vector<Item>& items, Item best, int capacity, int offset){
   Item total = best;
   Item localBest;
   for (int i = offset; i<items.size(); i++){
      if (items[i].weight < capacity){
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
      unsigned int start{0};
      {
         std::scoped_lock lock(indexMutex);
         if (nextIndex >= gItems.size()) {
            return;
         }
         start = nextIndex++;
      }

      if (gItems[start].weight > gCapacity) {
         continue;
      }

      Item current{gItems[start].weight, gItems[start].value};
      Item localBest = solve(gItems, current, gCapacity - gItems[start].weight, start + 1);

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

  unsigned int numThreads = std::stoul(argv[2]);
  if (numThreads == 0) {
    println("Number of threads must be > 0");
    return 1;
  }

  println("Number of Items: {}", gItems.size());

  unsigned int spawn = std::min(numThreads, static_cast<unsigned int>(gItems.size()));
  vector<thread> threads;
  for (unsigned int i = 0; i < spawn; ++i){
    threads.emplace_back(worker);
  }

  for (auto& t : threads){
    t.join();
  }

  println("{} {}", gBest.weight, gBest.value);
}
