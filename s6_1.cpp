#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <iomanip>

using namespace std;

struct Point {
    double x, y, z, speed, time;
};

class TrajectoryLogger {
private:
    string filename;
    vector<Point> points;

public:
    TrajectoryLogger(const string& fname) : filename(fname) {}

    void addPoint(double x, double y, double z, double speed, double time) {
        points.push_back({x, y, z, speed, time});
    }

    bool saveToCSV() {
        ofstream fout(filename);
        if (!fout.is_open()) return false;
        fout << "time,x,y,z,speed\n";
        for (const auto& p : points) {
            fout << p.time << "," << p.x << "," << p.y << "," << p.z << "," << p.speed << "\n";
        }
        fout.close();
        return true;
    }

    bool loadFromCSV() {
        ifstream fin(filename);
        if (!fin.is_open()) return false;
        string line;
        getline(fin, line);
        points.clear();
        while (getline(fin, line)) {
            stringstream ss(line);
            string val;
            Point p;
            getline(ss, val, ','); p.time = stod(val);
            getline(ss, val, ','); p.x = stod(val);
            getline(ss, val, ','); p.y = stod(val);
            getline(ss, val, ','); p.z = stod(val);
            getline(ss, val, ','); p.speed = stod(val);
            points.push_back(p);
        }
        fin.close();
        return true;
    }

    double calculateTotalDistance() {
        double dist = 0.0;
        for (size_t i = 1; i < points.size(); ++i) {
            double dx = points[i].x - points[i-1].x;
            double dy = points[i].y - points[i-1].y;
            double dz = points[i].z - points[i-1].z;
            dist += sqrt(dx*dx + dy*dy + dz*dz);
        }
        return dist;
    }

    double findMaxSpeed() {
        double maxS = 0.0;
        for (const auto& p : points) {
            if (p.speed > maxS) maxS = p.speed;
        }
        return maxS;
    }

    void printStatistics() {
        cout << "Total distance: " << calculateTotalDistance() << " m\n";
        cout << "Max speed: " << findMaxSpeed() << " m/s\n";
    }
};

int main() {
    TrajectoryLogger logger("trajectory.csv");
    logger.addPoint(10.5, 20.3, 100.0, 25.0, 0.0);
    logger.addPoint(15.2, 25.1, 105.0, 27.5, 1.5);
    logger.addPoint(20.8, 30.7, 110.0, 30.0, 3.0);

    logger.saveToCSV();
    logger.loadFromCSV();
    logger.printStatistics();

    return 0;
}
