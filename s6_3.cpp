#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

struct TelemetryData {
    double time;
    double altitude;
    double speed;
    double heading;
    double fuel;
};

class TelemetryLogger {
private:
    string currentFile;
    size_t maxFileSize;

public:
    TelemetryLogger(const string& filename, size_t maxSize = 1024 * 1024)
        : currentFile(filename), maxFileSize(maxSize) {}

    bool logData(double time, double altitude, double speed, double heading, double fuel) {
        rotateFileIfNeeded();
        ofstream fout(currentFile, ios::binary | ios::app);
        if (!fout.is_open()) return false;

        TelemetryData data = {time, altitude, speed, heading, fuel};
        fout.write(reinterpret_cast<char*>(&data), sizeof(TelemetryData));
        fout.close();
        return true;
    }

    void rotateFileIfNeeded() {
        ifstream check(currentFile, ios::binary | ios::ate);
        if (check.is_open()) {
            if (check.tellg() > static_cast<streamsize>(maxFileSize)) {
                check.close();
                string newFile = currentFile + ".bak";
                remove(newFile.c_str());
                rename(currentFile.c_str(), newFile.c_str());
            } else {
                check.close();
            }
        }
    }

    vector<TelemetryData> readLogFile(const string& filename) {
        vector<TelemetryData> data;
        ifstream fin(filename, ios::binary);
        if (!fin.is_open()) return data;

        fin.seekg(0, ios::end);
        streamsize size = fin.tellg();
        fin.seekg(0, ios::beg);

        size_t count = size / sizeof(TelemetryData);
        data.resize(count);

        fin.read(reinterpret_cast<char*>(data.data()), size);
        fin.close();
        return data;
    }

    void printLogSummary() {
        auto data = readLogFile(currentFile);
        cout << "Records in log: " << data.size() << "\n";
        if (!data.empty()) {
            cout << "First record time: " << data.front().time << "\n";
            cout << "Last record fuel: " << data.back().fuel << "\n";
        }
    }
};

int main() {
    TelemetryLogger logger("telemetry_001.bin");
    logger.logData(0.0, 100.0, 25.0, 45.0, 80.0);
    logger.logData(1.0, 105.0, 27.0, 46.0, 79.5);
    logger.logData(2.0, 110.0, 29.0, 47.0, 79.0);

    logger.printLogSummary();

    return 0;
}