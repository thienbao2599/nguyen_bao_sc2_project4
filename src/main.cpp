#include <iostream>
#include <vector>
#include <random>

int main(){

    int N, M, steps;
    int initial_sick, initial_immune;
    double pc, ph;

    std::cin >> N >> M >> steps;
    std::cin >> pc >> ph;
    std::cin >> initial_sick >> initial_immune;


    std::vector<int> x(M);
    std::vector<int> y(M);
    std::vector<int> status(M, 1);

    for(int i = 0; i < initial_sick; i++){
        status[i] = 2;
    }

    for(int i = initial_sick; i < initial_sick + initial_immune; i++){
        status[i] = 3;
    }


    std::mt19937 generator(42);
    std::uniform_int_distribution<int> position(0, N - 1);
    std::uniform_int_distribution<int> direction(0, 4);
    std::uniform_real_distribution<double> probability(0.0, 1.0);

    for(int i = 0; i < M; i++){
        x[i] = position(generator);
        y[i] = position(generator);
    }

    for(int i = 0; i < M; i++){
    std::cout << "Walker: " << i
              << " ; x = " << x[i]
              << " ; y = " << y[i]
              << " ; status = " << status[i] << "\n";
}

    

    for(int t = 1; t <= steps; t++){

        std::cout << "Step: " << t << "\n";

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

        for(int i = 0; i < M; i++){

            std::cout << "Walker: " << i
                    << " ; x = " << x[i]
                    << " ; y = " << y[i]
                    << " ; status = " << status[i] << "\n";
        }
    }






    return 0;
}

