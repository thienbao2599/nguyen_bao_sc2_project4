#include <iostream>
#include <vector>
#include <random>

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
    std::uniform_int_distribution<int> direction(0, 4);
    std::uniform_real_distribution<double> probability(0.0, 1.0);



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

    //update health status
        std::vector<int> new_status = status;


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

    
        for(int i = 0; i < M; i++){

            if(status[i] == 2){

                if(probability(generator) < ph){
                    new_status[i] = 3;
                }
            }
        }
        status = new_status;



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

