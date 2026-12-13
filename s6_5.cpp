#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

struct ValidationRule {
    string field;
    double min_val;
    double max_val;
};

class DataValidator {
private:
    vector<ValidationRule> rules;
    int totalChecks = 0;
    int passedChecks = 0;
    vector<string> errors;

    bool checkRule(const string& field, double value) {
        totalChecks++;
        for (const auto& r : rules) {
            if (r.field == field) {
                if (value < r.min_val || value > r.max_val) {
                    errors.push_back(field + ": ERROR - value " + to_string(value) +
                                     " out of bounds [" + to_string(r.min_val) + ", " + to_string(r.max_val) + "]");
                    return false;
                }
                passedChecks++;
                return true;
            }
        }
        return true;
    }

public:
    void addValidationRule(const string& field, double min, double max) {
        rules.push_back({field, min, max});
    }

    bool validateCoordinates(double x, double y, double z) {
        bool vx = checkRule("x", x);
        bool vy = checkRule("y", y);
        bool vz = checkRule("z", z);
        return vx && vy && vz;
    }

    bool validateSpeed(double speed) {
        return checkRule("speed", speed);
    }

    bool validateAcceleration(double acceleration) {
        return checkRule("acceleration", acceleration);
    }

    void generateValidationReport() {
        ofstream fout("validation_report.txt");
        fout << "Validation Report:\n";
        for (const auto& err : errors) {
            fout << err << "\n";
        }
        fout << "Overall result: " << getValidationScore() << "% data valid\n";
        fout.close();
    }

    double getValidationScore() {
        if (totalChecks == 0) return 100.0;
        return (static_cast<double>(passedChecks) / totalChecks) * 100.0;
    }
};

int main() {
    DataValidator validator;
    validator.addValidationRule("x", -10000, 10000);
    validator.addValidationRule("y", -10000, 10000);
    validator.addValidationRule("z", 0, 5000);
    validator.addValidationRule("speed", 0, 300);
    validator.addValidationRule("acceleration", 0, 20);

    validator.validateCoordinates(5000.5, 3000.2, 10000.0);
    validator.validateSpeed(350.0);
    validator.validateAcceleration(25.0);

    validator.generateValidationReport();
    cout << "Validation score: " << validator.getValidationScore() << "%\n";

    return 0;
}