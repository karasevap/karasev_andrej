#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

class TelemetryFilter {
private:
    vector<vector<string>> data;
    vector<vector<string>> filteredData;

public:
    bool loadFromCSV(const string& filename) {
        ifstream fin(filename);
        if (!fin.is_open()) return false;
        string line;
        while (getline(fin, line)) {
            stringstream ss(line);
            string val;
            vector<string> row;
            while (getline(ss, val, ',')) {
                row.push_back(val);
            }
            data.push_back(row);
        }
        fin.close();
        return true;
    }

    void filterData() {
        auto isValidAltitude = [](double alt) { return alt >= 0 && alt <= 20000; };
        auto isValidSpeed = [](double speed) { return speed >= 0 && speed <= 500; };

        filteredData.clear();
        filteredData.push_back(data[0]);

        for (size_t i = 1; i < data.size(); ++i) {
            double alt = stod(data[i][1]);
            double speed = stod(data[i][2]);

            if (isValidAltitude(alt) && isValidSpeed(speed)) {
                filteredData.push_back(data[i]);
            }
        }
    }

    bool saveToCSV(const string& filename) {
        ofstream fout(filename);
        if (!fout.is_open()) return false;
        for (const auto& row : filteredData) {
            for (size_t i = 0; i < row.size(); ++i) {
                fout << row[i];
                if (i < row.size() - 1) fout << ",";
            }
            fout << "\n";
        }
        fout.close();
        return true;
    }

    void printFilteredStats() {
        cout << "Original records: " << data.size() - 1 << "\n";
        cout << "Filtered records: " << filteredData.size() - 1 << "\n";
    }
};

int main() {
    ofstream init("telemetry.csv");
    init << "time,altitude,speed,heading,fuel\n";
    init << "0,1000,250,45,80\n";
    init << "1,1050,255,46,79\n";
    init << "2,-50,260,47,78\n";
    init << "3,1100,1000,48,77\n";
    init << "4,1150,265,49,76\n";
    init.close();

    TelemetryFilter filter;
    filter.loadFromCSV("telemetry.csv");
    filter.filterData();
    filter.saveToCSV("telemetry_filtered.csv");
    filter.printFilteredStats();

    return 0;
}