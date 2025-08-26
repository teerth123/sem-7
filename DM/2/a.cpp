#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <map>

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
    getline(file, line);  // Skip header

    while (getline(file, line)) {
        stringstream ss(line);
        string token;

        int semester;
        string subject, student;
        int mse, ese;

        // Semester
        getline(ss, token, ',');
        semester = stoi(token);

        // Subject
        getline(ss, subject, ',');

        // Student
        getline(ss, student, ',');

        // MSE
        getline(ss, token, ',');
        mse = stoi(token);

        // ESE
        getline(ss, token, ',');
        ese = stoi(token);

        // Create two records (MSE and ESE separately)
        data.push_back({student, semester, subject, "MSE", mse});
        data.push_back({student, semester, subject, "ESE", ese});
    }
    file.close();
    return data;
}

void rollUpBySemester(const vector<Record>& data) {
    map<int, int> semesterMarks;
    for (const auto& rec : data) {
        semesterMarks[rec.semester] += rec.marks;
    }
    cout << "Roll-up by semester (Total marks):\n";
    for (const auto& [semester, totalMarks] : semesterMarks) {
        cout << "Semester " << semester << ": " << totalMarks << endl;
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

int main() {
    string filename = "data.csv";  // use your CSV filename
    vector<Record> data = readCSV(filename);

    if (data.empty()) {
        cout << "No data loaded." << endl;
        return 1;
    }

    int choice = 0;
    while (choice != 5) {
        cout << "Choose an operation to perform:\n";
        cout << "1. Roll-up by Semester\n";
        cout << "2. Drill-down by Semester\n";
        cout << "3. Slice by Semester\n";
        cout << "4. Dice by Semester and Subject\n";
        cout << "5. Exit\n";
        cout << "Enter your choice (1-5): ";
        cin >> choice;

        switch (choice) {
            case 1: {
                rollUpBySemester(data);
                break;
            }
            case 2: {
                int semester;
                cout << "Enter the semester number to drill down (1-8): ";
                cin >> semester;
                drillDownSemester(data, semester);
                break;
            }
            case 3: {
                int semester;
                cout << "Enter the semester number to slice (1-8): ";
                cin >> semester;
                sliceBySemester(data, semester);
                break;
            }
            case 4: {
                int semester;
                string subject;
                cout << "Enter the semester number (1-8): ";
                cin >> semester;
                cout << "Enter the subject name: ";
                cin.ignore();
                getline(cin, subject);
                dice(data, semester, subject);
                break;
            }
            case 5:
                cout << "Exiting the program.\n";
                break;
            default:
                cout << "Invalid choice, please try again.\n";
                break;
        }
    }

    ofstream fout;
    fout.open("output.csv", ios::out | ios::app);
    for(auto it:data){
        fout<<it.student<<" "<<it.semester<<" "<<it.exam<<" "<<it.marks<<endl;
    }
    return 0;
}
