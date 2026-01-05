#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include "Highway.h"

    Highway::Highway(std::string name){
        std::ifstream MyFile(name);
        if(MyFile.is_open()){
            int km_file;
            std::string SoV_file;
            while(MyFile >> km_file >> SoV_file){ 
                if(ignoreCase(SoV_file) == "S"){
                    addSort(km_file, Svincoli, Varchi);
                }else if(ignoreCase(SoV_file) == "V"){
                    addSort(km_file, Varchi, Svincoli);
                }else{
                    throw std::invalid_argument("Scrittura errata nel campo di indicazione del varco o dello svincolo");
                }
            }
            MyFile.close();
            if(Svincoli.front() > Varchi.front() || Svincoli.back() < Varchi.back()) throw std::invalid_argument("Il primo e l'ultimo devono essere svincoli"); 
            if(Varchi.size() < 2) throw std::invalid_argument("Servono almeno 2 varchi");
        } else{
            throw std::invalid_argument("Errore nell'apertura del file");
          }
    }
    
    bool Highway::sameElem(int km, std::vector<int>& Vet){  
        for(int i = 0; i < Vet.size(); i++){
            if(Vet.at(i) == km) {
                return true;
            }
        }
        return false;
    }
    
    std::string Highway::ignoreCase(std::string str){
        if(str == "s") str = "S";
        else if(str == "v") str = "V";
        return str; 
    }
    
    void Highway::addSort(int km, std::vector<int>& ins, std::vector<int>& opp){
        if(sameElem(km, opp)){
            throw std::invalid_argument("Distanza minima tra uno svincolo e un varco è 1km");
        }else if(!sameElem(km, ins)){
            ins.push_back(km);
            int i = ins.size() - 2;
            while(i >= 0 && ins.at(i) > km){
                ins.at(i + 1) = ins.at(i);
                ins.at(i) = km; 
            }
         }
    }

    int Highway::getVarchiSize(){
        return Varchi.size();
    }
    
    int Highway::getSvincoliSize(){
        return Svincoli.size();
    }
    
    int Highway::distance(){
        return Svincoli.back();
    }
    
    int Highway::getFirstV(int ingS, int uscS){
        int varco = 0;
        int kmFirstS = Svincoli.at(ingS - 1);
        int kmLastS = Svincoli.at(uscS - 1);
        while((Varchi.at(varco) < kmFirstS) && varco < Varchi.size() - 1) varco++;
        if(Varchi.at(varco) < kmLastS) return varco + 1;
        else return 0;
    }
    
    int Highway::getLastV(int ingS, int uscS){
        int varco = 0;
        int kmFirstS = Svincoli.at(ingS - 1);
        int kmLastS = Svincoli.at(uscS - 1);
        while((Varchi.at(varco) < kmLastS) && varco < Varchi.size() - 1) varco++;
        if(varco < Varchi.size() - 1 && Varchi.at(varco - 1) > kmFirstS) return varco;
        if(varco == Varchi.size() - 1 && Varchi.at(varco) > kmFirstS) return varco + 1;
        return 0;
    }

    Highway::~Highway(){} 
    
    const std::vector<int>& Highway::get_Varchi() const{
        //restituisce road di SOLA lettura
        return Varchi;
    }

    const std::vector<int>& Highway::get_Svincoli() const{
        //restituisce road di SOLA lettura
        return Svincoli;
    }
 
std::ostream& operator<< (std::ostream& os, const Highway& a){
    const std::vector<int>& temp1 = a.get_Svincoli();
    os << "Svincoli:\n";
    for(int i = 0; i < temp1.size(); i++){
        os << "svincolo " << i + 1 << " al km " << temp1.at(i) << std::endl;
    }
    const std::vector<int>& temp2 = a.get_Varchi();
    os << "Varchi:\n";
    for(int i = 0; i < temp2.size(); i++){
        os << "varco " << i + 1 << " al km " << temp2.at(i) << std::endl;
    }
    return os;
}
