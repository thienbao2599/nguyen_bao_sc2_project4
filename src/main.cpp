#include <iostream>
#include <vector>
#include <random>
#include <fstream>
#include "simulation.h"

int main(){
    
    //This is the simulation parameters
    int N, M, steps;
    int initial_sick, initial_immune;
    double pc, ph;

    //This will read grid size, population and number of timesteps
    //read infection and healing probbilities
    //also read initial number of sick and immne workers
    std::cin >> N >> M >> steps;
    std::cin >> pc >> ph;
    std::cin >> initial_sick >> initial_immune;
    
    //Check input parameters
    if(!std::cin || N <= 0 || M <= 0 || steps < 0 ||
        pc < 0 || pc > 1 || ph < 0 || ph > 1 ||
        initial_sick < 0 || initial_immune < 0 ||
        initial_sick > M || initial_immune > M - initial_sick){

        std::cerr << "Invalid input parameters\n";
        return 1;
    }

    //1 = healthy, 2 = sick, 3 = immune
    //Store positions and health status of all walkers
    std::vector<int> x(M);
    std::vector<int> y(M);
    std::vector<int> status(M, 1);


    //Initialize sick walkers
    for(int i = 0; i < initial_sick; i++){
        status[i] = 2;
    }

    //Immune walkers
    for(int i = initial_sick; i < initial_sick + initial_immune; i++){
        status[i] = 3;
    }

    //This will define random distributions for positions, directions and proabilities
    std::mt19937 generator(42);
    std::uniform_int_distribution<int> position(0, N - 1);
    


    //Get random intial positions
    for(int i = 0; i < M; i++){
        x[i] = position(generator);
        y[i] = position(generator);
    }

    //count initial health states
    int healthy = M - initial_sick - initial_immune;
    int sick = initial_sick;
    int immune = initial_immune;

    std::cout << "# Time Healthy Sick Immune\n";

    std::cout << 0 << " " << healthy << " "
            << sick << " " << immune << "\n";

    


    //main simulation loop
    for(int t = 1; t <= steps; t++){

        move_walkers(x, y, N, M, generator);

        update_status(x, y, status, M, pc, ph, generator);


    if(t == 50){

        std::ofstream grid("run/grid.dat");

        for(int i = 0; i < M; i++){
            grid << x[i] << " " << y[i] << " "
                 << status[i] << "\n";
        }
    }


    //reset counters
    healthy = 0;
    sick = 0;
    immune = 0;

    //count walkers in each health state
    for(int i = 0; i < M; i++){

        if(status[i] == 1){
            healthy++;
        }

        if(status[i] == 2){
            sick++;
        }

        if(status[i] == 3){
            immune++;
        }
    }


    std::cout << t << " " << healthy << " "
            << sick << " " << immune << "\n";
        }






    return 0;
}

