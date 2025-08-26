//OLAP

#include <bits/stdc++.h>
#include <fstream>
#include <sstream>

using namespace std;

struct Record {
    string student;
    int semester;
    string subject;
    string exam;
    int marks;
};

vector<Record> readCSV(const string& filename) {
    vector<Record> data;
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Failed to open file: " << filename << endl;
        return data;
    }

    string line;
    getline(file, line);  // skip header

    while (getline(file, line)) {
        stringstream ss(line);
        string token;

        int semester;
        string subject, student;
        int mse, ese;

        getline(ss, token, ',');
        semester = stoi(token);
        getline(ss, subject, ',');
        getline(ss, student, ',');
        getline(ss, token, ',');
        mse = stoi(token);
        getline(ss, token, ',');
        ese = stoi(token);

        data.push_back({student, semester, subject, "MSE", mse});
        data.push_back({student, semester, subject, "ESE", ese});
    }
    file.close();
    return data;
}

void rollUpBySemester(const vector<Record>& data) {
    map<int, int> semesterMarks;
    for (const auto& rec : data) semesterMarks[rec.semester] += rec.marks;
    cout << "Roll-up by semester (Total marks):\n";
    for (const auto& [sem, tot] : semesterMarks) {
        cout << "Semester " << sem << ": " << tot << endl;
    }
    cout << endl;
}

void drillDownSemester(const vector<Record>& data, int semester) {
    cout << "Drill-down for Semester " << semester << ":\n";
    for (const auto& rec : data) {
        if (rec.semester == semester) {
            cout << rec.student << "\t" << rec.semester << "\t" 
                 << rec.subject << "\t" << rec.exam << "\t" << rec.marks << endl;
        }
    }
    cout << endl;
}

void sliceBySemester(const vector<Record>& data, int semester) {
    cout << "Slice: Data for Semester " << semester << ":\n";
    for (const auto& rec : data) {
        if (rec.semester == semester) {
            cout << rec.student << "\t" << rec.semester << "\t" 
                 << rec.subject << "\t" << rec.exam << "\t" << rec.marks << endl;
        }
    }
    cout << endl;
}

void dice(const vector<Record>& data, int semester, const string& subject) {
    cout << "Dice: Data for Semester " << semester << " and Subject '" << subject << "':\n";
    for (const auto& rec : data) {
        if (rec.semester == semester && rec.subject == subject) {
            cout << rec.student << "\t" << rec.semester << "\t" 
                 << rec.subject << "\t" << rec.exam << "\t" << rec.marks << endl;
        }
    }
    cout << endl;
}

void pivot(const vector<Record>& data, int semester) {
    map<string, map<string, int>> table;
    vector<string> exams = {"MSE", "ESE"};

    for (const auto& rec : data) {
        if (rec.semester == semester) {
            table[rec.subject][rec.exam] += rec.marks;
        }
    }

    cout << "Pivot for Semester " << semester << " (Subject vs Exam):\n";
    cout << "Subject\t";
    for (auto& e : exams) cout << e << "\t";
    cout << endl;

    for (auto& [sub, examMarks] : table) {
        cout << sub << "\t";
        for (auto& e : exams) {
            cout << examMarks[e] << "\t";
        }
        cout << endl;
    }
    cout << endl;
}

int main() {
    string filename = "data.csv";
    vector<Record> data = readCSV(filename);
    if (data.empty()) {
        cout << "No data loaded." << endl;
        return 1;
    }

    int choice = 0;
    while (choice != 6) {
        cout << "Choose an operation to perform:\n";
        cout << "1. Roll-up by Semester\n";
        cout << "2. Drill-down by Semester\n";
        cout << "3. Slice by Semester\n";
        cout << "4. Dice by Semester and Subject\n";
        cout << "5. Pivot by Semester\n";
        cout << "6. Exit\n";
        cout << "Enter your choice (1-6): ";
        cin >> choice;

        switch (choice) {
            case 1: rollUpBySemester(data); break;
            case 2: {
                int sem; cout << "Enter semester: "; cin >> sem;
                drillDownSemester(data, sem); break;
            }
            case 3: {
                int sem; cout << "Enter semester: "; cin >> sem;
                sliceBySemester(data, sem); break;
            }
            case 4: {
                int sem; string sub;
                cout << "Enter semester: "; cin >> sem;
                cout << "Enter subject: "; cin.ignore(); getline(cin, sub);
                dice(data, sem, sub); break;
            }
            case 5: {
                int sem; cout << "Enter semester: "; cin >> sem;
                pivot(data, sem); break;
            }
            case 6: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice.\n"; break;
        }
    }

    ofstream fout;
    fout.open("output.csv", ios::out | ios::app);
    for(auto it:data){
        fout<<it.student<<" "<<it.semester<<" "<<it.exam<<" "<<it.marks<<endl;
    }
    return 0;
}
