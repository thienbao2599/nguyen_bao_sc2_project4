#ifndef SIMULATION_H
#define SIMULATION_H

#include <vector>
#include <random>

//This will move walkers
void move_walkers(std::vector<int>& x, std::vector<int>& y,
                  int N, int M, std::mt19937& generator);


void update_status(const std::vector<int>& x,
                   const std::vector<int>& y,
                   std::vector<int>& status,
                   int M, double pc, double ph,
                   std::mt19937& generator);
                   
#endif


