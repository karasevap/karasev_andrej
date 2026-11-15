#include <iostream>
using namespace std;

class Gyroscope{
private:
    double angularVelocity;
    bool calibrationRequired;

public:
    Gyroscope(double av, bool cr): angularVelocity(av), calibrationRequired(cr){}
    void calibrate(){
        calibrationRequired = false;
    }
    void printStatus(){
        cout << "Skorost: " << angularVelocity << "| " << (calibrationRequired ? "kalibrovka trebyetca " : "kalibrovka ne trebyetca") << endl;
    }
};

int main()
{
    Gyroscope g1(120.5, true);
    g1.printStatus();
    g1.calibrate();
    g1.printStatus();
}
