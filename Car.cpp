#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <ctime>
#include "Car.h"

const int MIN_VEL = 80;
const int MAX_VEL = 190;

const int MIN_TIME = 5;
const int MAX_TIME = 15;

const double MIN_DELTA = 0.5;
const double MAX_DELTA = 10;

void Intervallo::rand_vel(){
    vel = randInt(MIN_VEL, MAX_VEL);
}

void Intervallo::rand_time(){
    time = randInt(MIN_TIME, MAX_TIME) * 60;
}

void Intervallo::set_vel(int v){
    vel = v;
}

void Intervallo::set_time(double t){
    time = t;
}
    
int Intervallo::get_vel() const{
    return vel;
}

double Intervallo::get_time() const{
    return time;
}

Car::Car(Highway a, double t){
    targa = generaTarga();
    ingresso = randInt(1, a.getSvincoliSize() - 1);
    uscita = randInt(ingresso + 1, a.getSvincoliSize());
    time_ing = t + randDouble(MIN_DELTA, MAX_DELTA);

    double distanzaTotale = a.distance();
    double distanzaPercorsa = 0;
    while(distanzaPercorsa < distanzaTotale){
        Intervallo i;
        i.rand_vel();
        i.rand_time();
        double distanzaIntervallo = i.get_vel() * i.get_time() / 3600;
       /* versione 1 (tronco ti)

        if(distanzaPercorsa + distanzaIntervallo > distanzaTotale){
            double distanzaRimasta = distanzaTotale - distanzaPercorsa;
            i.set_time((int)(distanzaRimasta / i.get_vel() * 3600));
            distanzaPercorsa = distanzaTotale;
        }else {
            distanzaPercorsa += distanzaIntervallo;
        }
        */
    /*  versione 2  */
        distanzaPercorsa += distanzaIntervallo;
       
        VelProfile.push_back(i);
    }
}

Car::~Car(){}

std::string Car::generaTarga() {
    std::string s = "";
    for (int i = 0; i < 2; i++)
        s += char('A' + randInt(0, 25));
    for (int i = 0; i < 3; i++)
        s += char('0' + randInt(0, 9));
    for (int i = 0; i < 2; i++)
        s += char('A' + randInt(0, 25));
    return s;
}

const std::vector<Intervallo>& Car::get_VelProfile() const{
    return VelProfile;
}

std::string Car::get_targa() const{
    return targa;
}

int Car::get_ingresso() const{
    return ingresso;
}

int Car::get_uscita() const{
    return uscita;
}

double Car::get_time_ing() const{
    return time_ing;
}

std::ostream& operator<< (std::ostream& os, const Intervallo& a){
    return os << a.get_vel() << " " << a.get_time();
}

std::ostream& operator<< (std::ostream& os, const Car& a){
    os << a.get_targa() << " " << a.get_ingresso() << " " << a.get_uscita() << " " << a.get_time_ing() << " ";
    const std::vector<Intervallo>& temp = a.get_VelProfile();
    for(int i = 0; i < temp.size(); i++){
        os << temp.at(i);
        if(i != temp.size() - 1) os << ", ";
    }
    return os << std::endl;
}

int randInt(int min, int max){
    std::srand(std::time(nullptr));
    return min + (std::rand() % (max - min + 1));
}

double randDouble(double min, double max){
    std::srand(std::time(nullptr));
    return min + rand() / (double)RAND_MAX * (max - min);
}