#include <iostream>
using namespace std;

class Engine{
private:
    double trust;
    double fuelFlow;
public:
    Engine(double T, double F): trust(T), fuelFlow(F){}
    double getSpecificImpulse(){
        return trust/(fuelFlow*9.81);
    }
    void printInfo(){
        cout << "Тяга: " << trust << "| Расход: " << fuelFlow << "| Удельный импульс: " << getSpecificImpulse() << endl;
    }
};



int main()
{
Engine el(5000, 2.5);
el.printInfo();

}
