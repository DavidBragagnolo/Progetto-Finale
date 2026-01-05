#include "Highway.h"
#include "Car.h"
#include "MakePassages.h"
#include <iostream>
#include <fstream>

int main(){
    try{
        Highway A4("Data/Highway.txt");

        double tempoCorrente = 0;
        std::ofstream Runs_out("Data/Runs.txt");
        for(int i = 0; i < NUM_CAR; i++){
            Car automobile(A4, tempoCorrente);
            tempoCorrente = automobile.get_time_ing();
            Runs_out << automobile;
        }    
        Runs_out.close();

        MakePassages(A4);
    }catch(const std::out_of_range& oor){
        std::cerr << "Out " << oor.what() << std::endl;
    }
    return 0;
}