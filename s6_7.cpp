#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>
#include <algorithm>

using namespace std;

class WaypointSorter {
private:
    struct Waypoint {
        int id;
        double x, y, z;
        string name;
        double distance;
    };
    vector<Waypoint> waypoints;

public:
    bool loadWaypoints(const string& filename) {
        ifstream fin(filename);
        if (!fin.is_open()) return false;
        string line;
        while (getline(fin, line)) {
            stringstream ss(line);
            string val;
            Waypoint w;
            getline(ss, val, ','); w.id = stoi(val);
            getline(ss, val, ','); w.x = stod(val);
            getline(ss, val, ','); w.y = stod(val);
            getline(ss, val, ','); w.z = stod(val);
            getline(ss, val, ','); w.name = val;
            w.distance = 0.0;
            waypoints.push_back(w);
        }
        fin.close();
        return true;
    }

    void calculateDistances(double current_x, double current_y, double current_z) {
        for (auto& w : waypoints) {
            double dx = w.x - current_x;
            double dy = w.y - current_y;
            double dz = w.z - current_z;
            w.distance = sqrt(dx*dx + dy*dy + dz*dz);
        }
    }

    void sortByDistance() {
        auto compareByDistance = [](const Waypoint& a, const Waypoint& b) {
            return a.distance < b.distance;
        };
        sort(waypoints.begin(), waypoints.end(), compareByDistance);
    }

    bool saveSortedWaypoints(const string& filename) {
        ofstream fout(filename);
        if (!fout.is_open()) return false;
        for (const auto& w : waypoints) {
            fout << w.id << "," << w.x << "," << w.y << "," << w.z << "," << w.name << "," << w.distance << "\n";
        }
        fout.close();
        return true;
    }

    void printWaypoints() {
        for (const auto& w : waypoints) {
            cout << "ID: " << w.id << " | " << w.name << " | Dist: " << w.distance << "\n";
        }
    }
};

int main() {
    ofstream init("waypoints.txt");
    init << "1,1000,500,2000,CheckpointA\n";
    init << "2,2000,1500,2500,CheckpointB\n";
    init << "3,500,1000,1500,CheckpointC\n";
    init << "4,3000,2000,3000,CheckpointD\n";
    init.close();

    WaypointSorter sorter;
    sorter.loadWaypoints("waypoints.txt");
    sorter.calculateDistances(800, 600, 1800);
    sorter.sortByDistance();
    sorter.saveSortedWaypoints("waypoints_sorted.txt");
    sorter.printWaypoints();

    return 0;
}