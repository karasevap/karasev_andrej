#include <iostream>;
#include <iomanip>
using namespace std;

class Engine{
private:
    double thrust;
    double fuelFlow;
    double fuel;
public:
    Engine(double th, double ff, double f): thrust(th), fuelFlow(ff), fuel(f){}
    double getThrust(){
        return thrust;
    }
    bool hasFuel(){
       return fuel > 0;
    }
    void burn(double dt){
        if (fuel != 0){
            fuel -= fuelFlow * dt;
        } else if (fuel < 0) {
            fuel = 0;
        }
    }
    double getFuel() const {
        return fuel;
    }
};

class Navigation{
private:
    double altitude;
    double velocity;
    double acceleration;
    double mass;
public:
    Navigation(double al, double v, double acc, double m): altitude(al), velocity(v), acceleration(acc), mass(m){}
    void update(double thrust, double dt){
        acceleration = thrust/mass - 9.81;
        velocity += acceleration*dt;
        altitude += velocity*dt;
    }
    void printStatus(double time){
        cout << "t= " << time << "| "<< "h= " << altitude << "| " << "v= " << velocity << "| " << "a= " << acceleration << endl;
    }
    double getAltitude() const {
        return altitude;
    }

};

class AutonomousFlightSystem{
private:
    Engine engine;
    Navigation nav;
    double time;
public:
    AutonomousFlightSystem(const Engine& e, const Navigation& n): engine(e), nav(n), time(0) {}
    void simulate(double dt, double totalTime) {
            while (time < totalTime && engine.hasFuel()) {
                engine.burn(dt);
                nav.update(engine.getThrust(), dt);
                nav.printStatus(time);
                time += dt;
            }
    }
    void printSummary() const {
            cout << "ostavsheeca toplivo: " << engine.getFuel() << endl;
    }

};

int main(){
    Engine engine(5000, 10, 10);
    Navigation nav(0, 0, 0, 1000);
    AutonomousFlightSystem system(engine, nav);

    system.simulate(0.1, 5.0);
    system.printSummary();

}