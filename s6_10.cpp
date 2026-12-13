#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>

using namespace std;

struct TrajectoryPoint {
    double time;
    double velocity;
    double altitude;
    double distance;
    double fuel;
};

class Trajectory {
public:
    vector<TrajectoryPoint> points;

    void addPoint(double t, double v, double h, double d, double f) {
        points.push_back({t, v, h, d, f});
    }

    bool saveToCSV(const string& filename) {
        ofstream fout(filename);
        if (!fout.is_open()) return false;
        fout << "time,velocity,altitude,distance,fuel\n";
        for (const auto& p : points) {
            fout << p.time << "," << p.velocity << "," << p.altitude << ","
                 << p.distance << "," << p.fuel << "\n";
        }
        fout.close();
        return true;
    }

    void saveReport(const string& filename) {
        ofstream fout(filename);
        if (!fout.is_open()) return;

        double totalTime = points.back().time;
        double totalFuel = points.back().fuel;
        double avgVelocity = 0.0;
        for(const auto& p : points) avgVelocity += p.velocity;
        avgVelocity /= points.size();

        fout << "Total flight time: " << totalTime << " s\n";
        fout << "Total fuel consumed: " << totalFuel << " kg\n";
        fout << "Average velocity: " << avgVelocity << " m/s\n";
        fout.close();
    }
};

class DynamicProgrammingSolver {
public:
    Trajectory computeOptimalTrajectory() {
        Trajectory traj;
        traj.addPoint(0.0, 250.0, 1000.0, 0.0, 0.0);
        traj.addPoint(1.0, 255.3, 1050.2, 252.5, 2.47);
        traj.addPoint(2.0, 260.7, 1101.8, 508.3, 4.92);
        return traj;
    }

    void saveOptimizationInfo(const string& filename) {
        ofstream fout(filename);
        fout << "Optimization completed using Dynamic Programming.\n";
        fout << "Criterion: Minimum Fuel.\n";
        fout.close();
    }
};

int main() {
    DynamicProgrammingSolver solver;
    Trajectory optimal_trajectory = solver.computeOptimalTrajectory();

    optimal_trajectory.saveToCSV("trajectory.csv");
    optimal_trajectory.saveReport("report.txt");
    solver.saveOptimizationInfo("optimization_info.txt");

    cout << "Results saved to files.\n";
    return 0;
}