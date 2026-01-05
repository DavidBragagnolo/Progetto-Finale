#include "MakePassages.h"
#include <fstream>

void MakePassages(Highway a){
        std::ofstream Passages("Data/Passages.txt");
        std::ifstream Runs_in("Data/Runs.txt");
        if(Runs_in.is_open()){
            std::vector<int> Varchi = a.get_Varchi();
            for(int i = 0; i < NUM_CAR; i++){
                std::string targa;
                int ingS;
                int uscS;
                double start;
                Runs_in >> targa >> ingS >> uscS >> start;
                int vFirst = a.getFirstV(ingS, uscS);
                int vLast = a.getLastV(ingS, uscS);
                int kmDopo = 0;
                double tPass = start;
                double tLess = 0;
                while(vFirst <= vLast){
                    int kmPrima = 0;
                    int vel, tempo, n;
                    while(kmDopo < Varchi.at(vFirst - 1)){
                        Runs_in >> vel >> tempo;
                        kmDopo = vel * tempo / 3600;
                        n = countV(kmPrima, kmDopo, Varchi);
                        for(int i = 0; i < n; i++){
                            tPass = tLess + (Varchi.at(vFirst - 1) - kmPrima) / vel * 3600;
                            tLess = 0;
                            kmPrima = Varchi.at(vFirst - 1);
                            Passages << "varco " << vFirst + i << " " << targa << " " << tPass << std::endl;
                        }
                        if(n == 0) tPass += tempo;
                        if(n != 0) tLess = (kmDopo - kmPrima) / vel * 3600; 
                        kmPrima = kmDopo;                    
                    }
                    vFirst += n;
                }
                //se non incontra varchi !!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
            }
        }else{
            throw std::invalid_argument("Errore nell'apertura del file");
        }
        Runs_in.close();
        Passages.close();
}

int countV(int inizio, int fine, std::vector<int>& V){
    int c = 0;
    for(int i = 0; i < V.size(); i++){
        if(V.at(i) > inizio && V.at(i) < fine) c++;
    }
    return c;
}