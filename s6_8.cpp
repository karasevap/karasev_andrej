#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <numeric>

using namespace std;

class FuelAnalyzer {
private:
    vector<double> time_data;
    vector<double> fuel_data;
    vector<double> rpm_data;
    vector<int> anomaly_indices;

public:
    bool loadData(const string& filename) {
        ifstream fin(filename);
        if (!fin.is_open()) return false;
        string line;
        getline(fin, line);
        while (getline(fin, line)) {
            stringstream ss(line);
            string val;
            getline(ss, val, ','); time_data.push_back(stod(val));
            getline(ss, val, ','); fuel_data.push_back(stod(val));
            getline(ss, val, ','); rpm_data.push_back(stod(val));
        }
        fin.close();
        return true;
    }

    void detectAnomalies() {
        double avg = calculateAverageConsumption();
        auto isAnomaly = [avg, threshold = 1.5](double consumption) {
            return consumption > avg * threshold;
        };

        anomaly_indices.clear();
        for (size_t i = 0; i < fuel_data.size(); ++i) {
            if (isAnomaly(fuel_data[i])) {
                anomaly_indices.push_back(i);
            }
        }
    }

    double calculateAverageConsumption() {
        if (fuel_data.empty()) return 0.0;
        double sum = accumulate(fuel_data.begin(), fuel_data.end(), 0.0);
        return sum / fuel_data.size();
    }

    void generateReport(const string& filename) {
        ofstream fout(filename);
        fout << "Fuel Analysis Report\n";
        fout << "Average consumption: " << calculateAverageConsumption() << "\n";
        fout << "Anomalies detected at times:\n";
        for (int idx : anomaly_indices) {
            fout << "Time: " << time_data[idx] << "s, Fuel: " << fuel_data[idx]
                 << ", RPM: " << rpm_data[idx] << "\n";
        }
        fout.close();
    }
};

int main() {
    ofstream init("fuel_data.csv");
    init << "time,fuel_consumption,engine_rpm\n";
    init << "0,120,8000\n";
    init << "1,125,8100\n";
    init << "2,130,8200\n";
    init << "3,200,8300\n";
    init << "4,128,8250\n";
    init << "5,126,8150\n";
    init.close();

    FuelAnalyzer analyzer;
    analyzer.loadData("fuel_data.csv");
    analyzer.detectAnomalies();
    analyzer.generateReport("fuel_report.txt");

    cout << "Report generated.\n";
    return 0;
}