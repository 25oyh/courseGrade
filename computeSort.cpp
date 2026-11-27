#include "computeSort.h"

#include <print>
using std::println;
using std::print;

#include <algorithm>
using std::ranges::stable_sort;

double score(Grade &g);

void computeSort(Coursegrade &cg)
{
    println("Processing all the grade...");
    for (auto &g : cg) {
        g.total = score(g);
    }
    stable_sort(cg,[](auto& g1,auto &g2 )
    {
        return g1.total<=g2.total;
    });
  println("Sort done!");
}