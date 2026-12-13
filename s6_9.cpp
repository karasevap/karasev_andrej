#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

class Aircraft {
public:
    double mass;
    double wing_area;
    double Cx, Cy;
    double max_thrust;
    double specific_consumption;

    bool loadFromFile(const string& filename) {
        ifstream fin(filename);
        if (!fin.is_open()) return false;
        string line;
        while (getline(fin, line)) {
            stringstream ss(line);
            string key, val;
            getline(ss, key, '=');
            getline(ss, val, '=');

            if (key == "mass") mass = stod(val);
            else if (key == "wing_area") wing_area = stod(val);
            else if (key == "Cx") Cx = stod(val);
            else if (key == "Cy") Cy = stod(val);
            else if (key == "max_thrust") max_thrust = stod(val);
            else if (key == "specific_consumption") specific_consumption = stod(val);
        }
        fin.close();
        return true;
    }

    void printParams() {
        cout << "Aircraft Mass: " << mass << ", Thrust: " << max_thrust << "\n";
    }
};

class Environment {
private:
    struct AtmospherePoint {
        double altitude;
        double density;
        double pressure;
    };
    vector<AtmospherePoint> table;

public:
    bool loadAtmosphereTable(const string& filename) {
        ifstream fin(filename);
        if (!fin.is_open()) return false;
        string line;
        getline(fin, line);
        while (getline(fin, line)) {
            stringstream ss(line);
            string val;
            AtmospherePoint p;
            getline(ss, val, ','); p.altitude = stod(val);
            getline(ss, val, ','); p.density = stod(val);
            getline(ss, val, ','); p.pressure = stod(val);
            table.push_back(p);
        }
        fin.close();
        sort(table.begin(), table.end(), [](const AtmospherePoint& a, const AtmospherePoint& b) {
            return a.altitude < b.altitude;
        });
        return true;
    }

    double getDensity(double altitude) {
        if (table.empty()) return 1.225;
        if (altitude <= table.front().altitude) return table.front().density;
        if (altitude >= table.back().altitude) return table.back().density;

        for (size_t i = 0; i < table.size() - 1; ++i) {
            if (altitude >= table[i].altitude && altitude <= table[i+1].altitude) {
                double ratio = (altitude - table[i].altitude) / (table[i+1].altitude - table[i].altitude);
                return table[i].density + ratio * (table[i+1].density - table[i].density);
            }
        }
        return table.back().density;
    }
};

int main() {
    ofstream ac_file("aircraft_params.txt");
    ac_file << "mass=18400\nwing_area=62\nCx=0.02\nCy=3.45\nmax_thrust=14500\nspecific_consumption=0.75\n";
    ac_file.close();

    ofstream env_file("atmosphere.csv");
    env_file << "altitude,density,pressure\n0,1.225,101325\n1000,1.112,89880\n2000,1.007,79500\n";
    env_file.close();

    Aircraft ac;
    ac.loadFromFile("aircraft_params.txt");
    ac.printParams();

    Environment env;
    env.loadAtmosphereTable("atmosphere.csv");
    cout << "Density at 500m: " << env.getDensity(500) << "\n";

    return 0;
}