#include <bits/stdc++.h>
using namespace std;

struct Record {
    string player;
    string result;
    string opening;
};

vector<Record> loadCSV(const string& filename) {
    vector<Record> data;
    ifstream file(filename);
    string line;

    getline(file, line); // skip header
    while (getline(file, line)) {
        stringstream ss(line);
        string index, player, result, opening;

        getline(ss, index, ',');
        getline(ss, player, ',');
        getline(ss, result, ',');
        getline(ss, opening, ',');

        data.push_back({player, result, opening});
    }
    return data;
}

double computeTWeight(const vector<Record>& data, const string& player, const string& opening) {
    int total = 0, count = 0;
    for (auto &r : data) {
        if (r.player == player) {
            total++;
            if (r.opening == opening) count++;
        }
    }
    return (total > 0) ? (double)count / total : 0.0;
}

double computeDWeight(const vector<Record>& data, const string& player, const string& opening) {
    // Find other player
    string other = "";
    for (auto &r : data) {
        if (r.player != player) {
            other = r.player;
            break;
        }
    }
    double t1 = computeTWeight(data, player, opening);
    double t2 = computeTWeight(data, other, opening);
    return t1 - t2;
}

void solve(const vector<Record>& data, const string& outputFile) {
    ofstream out(outputFile);
    out << "Player,Opening,T-weight,D-weight\n";

    set<string> players, openings;
    for (auto &r : data) {
        players.insert(r.player);
        openings.insert(r.opening);
    }

    for (auto &player : players) {
        for (auto &opening : openings) {
            double tw = computeTWeight(data, player, opening);
            double dw = computeDWeight(data, player, opening);
            out << player << "," << opening << "," << tw << "," << dw << "\n";
        }
    }

    cout << "Output written to " << outputFile << endl;
}

int main() {
    vector<Record> data = loadCSV("data.csv");
    solve(data, "output.csv");
    return 0;
}
