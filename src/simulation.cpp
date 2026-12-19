#include "simulation.h"

void move_walkers(std::vector<int>& x, std::vector<int>& y,
                  int N, int M, std::mt19937& generator){

    std::uniform_int_distribution<int> direction(0, 4);

    for(int i = 0; i < M; i++){

        int d = direction(generator);

        if(d == 1){
            x[i] = (x[i] + 1) % N;
        }

        if(d == 2){
            x[i] = (x[i] - 1 + N) % N;
        }

        if(d == 3){
            y[i] = (y[i] + 1) % N;
        }

        if(d == 4){
            y[i] = (y[i] - 1 + N) % N;
        }
    }
}

// update health status
void update_status(const std::vector<int>& x,
                   const std::vector<int>& y,
                   std::vector<int>& status,
                   int M, double pc, double ph,
                   std::mt19937& generator){

    std::uniform_real_distribution<double> probability(0.0, 1.0);

    std::vector<int> new_status = status;

    // infection
    for(int i = 0; i < M; i++){

        if(status[i] == 1){

            for(int j = 0; j < M; j++){

                if(status[j] == 2 && x[i] == x[j] && y[i] == y[j]){

                    if(probability(generator) < pc){
                        new_status[i] = 2;
                    }

                    break;
                }
            }
        }
    }

    //recovery
    for(int i = 0; i < M; i++){

        if(status[i] == 2){

            if(probability(generator) < ph){
                new_status[i] = 3;
            }
        }
    }

    status = new_status;
}


