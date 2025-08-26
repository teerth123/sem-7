//5 number summary

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Function to compute median of a sorted vector
double median(vector<int> arr) {
    int n = arr.size();
    if (n % 2 == 0) {
        return (arr[n/2 - 1] + arr[n/2]) / 2.0;
    } else {
        return arr[n/2];
    }
}

int main() {
    // Dataset: age and category
    vector<int> ages = {5, 8, 12, 15, 18, 22, 25, 30, 35, 45, 60, 70};
    vector<string> category = {"Kid","Kid","Teen","Teen","Teen",
                               "Adult","Adult","Adult","Adult","Adult",
                               "Senior","Senior"};

    // Sort ages
    sort(ages.begin(), ages.end());

    int n = ages.size();

    // Minimum and Maximum
    int minimum = ages.front();
    int maximum = ages.back();

    // Median
    double med = median(ages);

    // Lower half (for Q1)
    vector<int> lower(ages.begin(), ages.begin() + n/2);
    double q1 = median(lower);

    // Upper half (for Q3)
    vector<int> upper;
    if (n % 2 == 0)
        upper = vector<int>(ages.begin() + n/2, ages.end());
    else
        upper = vector<int>(ages.begin() + n/2 + 1, ages.end());
    double q3 = median(upper);

    // Output dataset
    cout << "Dataset (Age - Category):\n";
    for (int i = 0; i < n; i++) {
        cout << ages[i] << " - " << category[i] << endl;
    }

    // Output summary
    cout << "\nFive-Number Summary:\n";
    cout << "Minimum: " << minimum << endl;
    cout << "Q1 (25th percentile): " << q1 << endl;
    cout << "Median (50th percentile): " << med << endl;
    cout << "Q3 (75th percentile): " << q3 << endl;
    cout << "Maximum: " << maximum << endl;

    return 0;
}
