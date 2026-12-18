#include <iostream>
#include <vector>
#include <random>

int main(){

    int N, M, steps;

    std::cin >> N >> M >> steps;

    std::vector<int> x(M);
    std::vector<int> y(M);
    std::vector<int> status(M, 1);

    std::mt19937 generator(42);
    std::uniform_int_distribution<int> position(0, N - 1);
    std::uniform_int_distribution<int> direction(0, 4);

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

        std::cout << "Walker: " << i
                  << " ; x = " << x[i]
                  << " ; y = " << y[i]
                  << " ; status = " << status[i] << "\n";
    }
}






    return 0;
}

