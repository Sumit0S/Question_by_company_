#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>
#include <nlohmann/json.hpp>  // install via: brew install nlohmann-json (or use single header file)

using namespace std;
using json = nlohmann::json;

// Convert encoded string to integer given base
long long decode(const string& value, int base) {
    return stoll(value, nullptr, base);
}

// Evaluate Lagrange interpolation at x=0 to get constant term
double lagrange(const vector<pair<int, long long>>& points, int k) {
    double result = 0;
    for (int i = 0; i < k; i++) {
        double term = points[i].second;
        for (int j = 0; j < k; j++) {
            if (i != j) {
                term *= (0 - points[j].first) * 1.0 / (points[i].first - points[j].first);
            }
        }
        result += term;
    }
    return result;
}

int main() {
    // Read JSON input
    ifstream in("input.json");
    if (!in) {
        cerr << "Error: input.json not found!" << endl;
        return 1;
    }

    json j;
    in >> j;

    int n = j["keys"]["n"];
    int k = j["keys"]["k"];

    vector<pair<int, long long>> points;
    for (auto& el : j.items()) {
        if (el.key() == "keys") continue;
        int x = stoi(el.key());
        int base = stoi(el.value()["base"].get<string>());
        string val = el.value()["value"];
        long long y = decode(val, base);
        points.push_back({x, y});
    }

    sort(points.begin(), points.end());

    double c = lagrange(points, k);

    cout << "Constant term c = " << (long long)round(c) << endl;
}
