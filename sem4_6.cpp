#include <iostream>
using namespace std;

class RocketStage{
private:
    double thrust;
    double burnTime;
    double mass;
public:
    RocketStage(double th, double bt, double m): thrust(th), burnTime(bt), mass(m){}
    double getDeltaV(){
        return thrust*burnTime/mass;
    }
    void printinfo(){
        cout << "Tiaga: " << thrust << ", time of work: " <<  burnTime << ", massa: " << mass << endl;
    }
};

int main()
{
    RocketStage s1(5000, 10, 1000);
    RocketStage s2(7000, 8, 900);
    RocketStage s3(9000, 6, 800);
    s1.printinfo();
    s2.printinfo();
    s3.printinfo();
    double totalV;
    totalV=s1.getDeltaV()+s2.getDeltaV()+s3.getDeltaV();
    cout << "Skorost rakety: " << totalV << endl;
    return 0;
}
