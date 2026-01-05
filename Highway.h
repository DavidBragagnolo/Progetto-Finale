#include <iostream>
#include <string>
#include <vector>
#ifndef Highway_h
#define Highway_h

class Highway{
    public:
        Highway(std::string name);
        ~Highway();
        
        const std::vector<int>& get_Varchi() const; // serve per la visualizzazione
        const std::vector<int>& get_Svincoli() const;
        int getVarchiSize();
        int getSvincoliSize();
        int distance();
        int getFirstV(int ingS, int uscS);
        int getLastV(int ingS, int uscS);

    private:
        std::vector<int> Varchi;
        std::vector<int> Svincoli;

        void addSort(int km, std::vector<int>& ins, std::vector<int>& opp);
        void addNumber();
        std::string ignoreCase(std::string str);
        bool sameElem(int km, std::vector<int>& Vet);
};

std::ostream& operator<< (std::ostream& os, const Highway& a);

#endif //Highway.h
