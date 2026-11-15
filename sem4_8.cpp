#include <iostream>
using namespace std;
class NavigationSystem{
private:
    double x, y;
    double velocityX, velocityY;
    bool gpsAvailiable;
public:
    NavigationSystem(double x0, double y0, double vx, double vy, bool ga): x(x0), y(y0), velocityX(vx), velocityY(vy), gpsAvailiable(ga){}
    void integratePosition(double dt){
        if (dt <= 0) return;
            x += velocityX * dt;
            y += velocityY * dt;
    }
    void correctGPS(double realX, double realY){
        if (!gpsAvailiable){
            x = (x+realX)/2.0;
            y = (y+realY)/2.0;
        }
    }
    void PrintPosition(){
        cout << "Corrested coordinate: " << x << ", " << y << endl;
    }
};

int main()
{
    NavigationSystem nav(0, 0, 100, 50, true);
    nav.integratePosition(1);
    nav.correctGPS(110, 60);
    nav.PrintPosition();
    return 0;
}
