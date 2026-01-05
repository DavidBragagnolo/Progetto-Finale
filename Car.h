#include <iostream>
#include <string>
#include <vector>
#include "Highway.h"
#ifndef Car_h
#define Car_h

struct Intervallo{
    int vel;
    double time;
    
    void rand_vel();
    void rand_time();
    
    void set_vel(int v);
    void set_time(double t);

    int get_vel() const;
    double get_time() const;
};

class Car{
    public:
        Car(Highway a, double t);
        ~Car();
        
        const std::vector<Intervallo>& get_VelProfile() const; // serve per la visualizzazione
        std::string get_targa() const;
        int get_ingresso() const;
        int get_uscita() const;
        double get_time_ing() const;

    private:
        std::string targa;
        int ingresso;
        int uscita;
        double time_ing;
        std::vector<Intervallo> VelProfile;

        std::string generaTarga();
};

std::ostream& operator<< (std::ostream& os, const Intervallo& a); 
std::ostream& operator<< (std::ostream& os, const Car& a);

int randInt(int min, int max);
double randDouble(double min, double max);

#endif //Car.h