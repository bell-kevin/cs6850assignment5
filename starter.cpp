#include <iostream>
#include <fstream>
#include <vector>
#include <print>

using std::istream;
using std::ifstream;
using std::vector;
using std::print;
using std::println;

struct Item{
  int weight{ 0 };
  int value{ 0 };

   friend istream& operator>>(istream& in, Item& I){
      in >> I.weight >> I.value;
      return in;
   }
};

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

int main(int argc, char* argv[]){

  argc = 2;
   
  if ( argc < 2 ){
    println("Usage: assign1 input_file");
    return 1;
  }
  ifstream infile;
  infile.open(argv[1]);
  int capacity = 0;
  infile >> capacity;
  vector<Item> items;

  Item nextItem;
  int tmp = 0;
  while(infile >> nextItem){
    items.push_back(nextItem);
  }
  println("Number of Items: {}", items.size());
  Item bestOverall;
  bestOverall = solve(items, bestOverall, capacity, 0);
  println("{} {}", bestOverall.weight, bestOverall.value);
}
