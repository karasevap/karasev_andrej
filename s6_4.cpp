#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <cmath>

using namespace std;

struct Waypoint {
    int id;
    double x, y, z;
    double speed;
    string desc;
};

class WaypointManager {
private:
    vector<Waypoint> route;
    string filename = "waypoints.txt";
    size_t currentIndex = 0;

public:
    void addWaypoint(int id, double x, double y, double z, double speed, const string& desc) {
        route.push_back({id, x, y, z, speed, desc});
    }

    bool saveRoute() {
        ofstream fout(filename);
        if (!fout.is_open()) return false;
        for (const auto& w : route) {
            fout << w.id << "," << w.x << "," << w.y << "," << w.z << "," << w.speed << "," << w.desc << "\n";
        }
        fout.close();
        return true;
    }

    bool loadRoute() {
        ifstream fin(filename);
        if (!fin.is_open()) return false;
        string line;
        route.clear();
        while (getline(fin, line)) {
            stringstream ss(line);
            string val;
            Waypoint w;
            getline(ss, val, ','); w.id = stoi(val);
            getline(ss, val, ','); w.x = stod(val);
            getline(ss, val, ','); w.y = stod(val);
            getline(ss, val, ','); w.z = stod(val);
            getline(ss, val, ','); w.speed = stod(val);
            getline(ss, val, ','); w.desc = val;
            route.push_back(w);
        }
        fin.close();
        return true;
    }

    double calculateTotalDistance() {
        double dist = 0.0;
        for (size_t i = 1; i < route.size(); ++i) {
            double dx = route[i].x - route[i-1].x;
            double dy = route[i].y - route[i-1].y;
            double dz = route[i].z - route[i-1].z;
            dist += sqrt(dx*dx + dy*dy + dz*dz);
        }
        return dist;
    }

    Waypoint getNextWaypoint() {
        if (currentIndex < route.size()) return route[currentIndex];
        return route.back();
    }

    bool checkWaypointReached(double x, double y, double z) {
        if (currentIndex >= route.size()) return false;
        Waypoint curr = route[currentIndex];
        double dist = sqrt(pow(x - curr.x, 2) + pow(y - curr.y, 2) + pow(z - curr.z, 2));
        if (dist < 5.0) {
            currentIndex++;
            return true;
        }
        return false;
    }

    void printRouteInfo() {
        cout << "Route loaded: " << route.size() << " points\n";
        cout << "Total distance: " << calculateTotalDistance() << " meters\n";
        if (!route.empty()) {
            Waypoint next = getNextWaypoint();
            cout << "Next point: " << next.desc << " (" << next.x << ", " << next.y << ", " << next.z << ")\n";
        }
    }
};

int main() {
    WaypointManager manager;
    manager.addWaypoint(1, 0.0, 0.0, 100.0, 25.0, "Start");
    manager.addWaypoint(2, 100.0, 50.0, 150.0, 30.0, "CheckpointA");
    manager.addWaypoint(3, 200.0, 100.0, 200.0, 35.0, "CheckpointB");

    manager.saveRoute();
    manager.loadRoute();
    manager.printRouteInfo();

    return 0;
}