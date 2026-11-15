#include <iostream>
using namespace std;
class AutonomousControl{
private:
    double altitude;
    double thrust;
    double targetAltitude;
public:
    AutonomousControl(double al, double th, double ta): altitude(al), thrust(th), targetAltitude(ta){}
        void updateControl(){
            if (altitude < targetAltitude){
                thrust += 100;
            }else{
                thrust -= 100;
            }
        }

        void simulateStep(double dt){
            altitude += (thrust/500)*dt;
        }
        void printStatus(){
            cout << "Altitude: " << altitude << ", thrust: " << thrust << endl;
        }
};

int main()
{
    AutonomousControl ac(0, 2000, 5000);
    for (int i = 0; i < 5; ++i) {
     ac.updateControl();
     ac.simulateStep(1.0);
     ac.printStatus();
    }
    return 0;
}
