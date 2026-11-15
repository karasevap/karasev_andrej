#include <iostream>
using namespace std;
class FlightComputer{
private:
    double altitude;
    double velocity;
    double fuel;
    double thrust;
public:
    FlightComputer(double al, double v, double f, double th): altitude(al), velocity(v), fuel(f), thrust(th){}
    void simulateStep(double dt){
        velocity += (thrust/1000 - 9.8)*dt;
        altitude += velocity*dt;
        fuel -= dt*2;
    }
    void printstatus(double t){
        cout << "t="  << t << ", visota: " << altitude << ", skorost: " << velocity << ", toplivo: " << fuel << endl;
    }
};

int main()
{
    FlightComputer fc(0, 0, 100, 12000);
    double t = 0.0;
    const double dt = 0.5;
    for(int i = 0; i<5; i++){
        fc.simulateStep(0.5);
        t += dt;
        fc.printstatus(t);
    }
    return 0;
}
