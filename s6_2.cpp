#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <algorithm>

using namespace std;

struct Target {
    int id;
    string name;
    double x, y, z;
    double priority;
    double distance;
};

class TargetManager {
private:
    vector<Target> targets;
    string filename = "targets.txt";

public:
    void addTarget(int id, const string& name, double x, double y, double z, double priority, double distance) {
        targets.push_back({id, name, x, y, z, priority, distance});
    }

    bool removeTarget(int target_id) {
        auto it = remove_if(targets.begin(), targets.end(), [target_id](const Target& t) {
            return t.id == target_id;
        });
        if (it != targets.end()) {
            targets.erase(it, targets.end());
            return true;
        }
        return false;
    }

    bool saveTargetsToFile() {
        ofstream fout(filename);
        if (!fout.is_open()) return false;
        for (const auto& t : targets) {
            fout << t.id << "," << t.name << "," << t.x << "," << t.y << ","
                 << t.z << "," << t.priority << "," << t.distance << "\n";
        }
        fout.close();
        return true;
    }

    bool loadTargetsFromFile() {
        ifstream fin(filename);
        if (!fin.is_open()) return false;
        string line;
        targets.clear();
        while (getline(fin, line)) {
            stringstream ss(line);
            string val;
            Target t;
            getline(ss, val, ','); t.id = stoi(val);
            getline(ss, val, ','); t.name = val;
            getline(ss, val, ','); t.x = stod(val);
            getline(ss, val, ','); t.y = stod(val);
            getline(ss, val, ','); t.z = stod(val);
            getline(ss, val, ','); t.priority = stod(val);
            getline(ss, val, ','); t.distance = stod(val);
            targets.push_back(t);
        }
        fin.close();
        return true;
    }

    vector<Target> getHighPriorityTargets(double min_priority) {
        vector<Target> res;
        for (const auto& t : targets) {
            if (t.priority >= min_priority) res.push_back(t);
        }
        return res;
    }

    void sortByDistance() {
        sort(targets.begin(), targets.end(), [](const Target& a, const Target& b) {
            return a.distance < b.distance;
        });
    }

    void printTargets() {
        for (const auto& t : targets) {
            cout << "ID: " << t.id << ", " << t.name << ", Position:(" << t.x << ", " << t.y << ", " << t.z
                 << "), Priority: " << t.priority << ", Distance: " << t.distance << "\n";
        }
    }
};

int main() {
    TargetManager manager;
    manager.addTarget(1, "Name1", 100.5, 200.3, 50.0, 0.8, 1500.0);
    manager.addTarget(2, "Name2", 150.2, 180.7, 300.0, 0.9, 2000.0);
    manager.addTarget(3, "Name3", 50.0, 50.0, 10.0, 0.1, 500.0);
    manager.addTarget(4, "Name4", 200.0, 100.0, 20.0, 0.7, 1800.0);

    manager.saveTargetsToFile();
    manager.sortByDistance();
    manager.printTargets();

    return 0;
}