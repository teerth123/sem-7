#include <bits/stdc++.h>
#include <fstream>
#include <sstream>

using namespace std;

vector<pair<string, long long>> readData(string filename)
{
    vector<pair<string, long long>> data;
    ifstream file(filename);
    if (!file.is_open())
    {
        cout << "Error, file cannot be opened" << endl;
        return data;
    }

    string line;
    if(getline(file, line)){
        //skipping header line
    }

    while (getline(file, line))
    {
        stringstream ss(line); // access the lines from csv
        string value;

        vector<string> row;
        while (getline(ss, value, ','))
        {
            row.push_back(value);
        }
        try{
            data.push_back(make_pair(row[2], stoll(row[5])));
        }
        catch(...){
            cout<<"error found "<<row[5]<<endl;
        }
    }

    return data;
}

vector<double> zNormalization(vector<pair<string, long long>> &data)
{
    vector<double> z;

    auto maxIt = max_element(data.begin(), data.end(),
                             [](const pair<string,long long> &a, const pair<string,long long> &b){
                                 return a.second < b.second;
                             });
    long long maxi = maxIt->second;
    int j = to_string(maxi).size();

    for(auto &it : data){
        double ans = (double)it.second / pow(10.0, j);
        // round to 4 decimal places properly
        ans = round(ans * 10000) / 10000;
        z.push_back(ans);
    }

    return z;
}


// vector<long long> minMaxNorm(vector<pair<string, long long>> &data)
// {
// }

// vector<long long> decimalNorm(vector<pair<string, long long>> &data)
// {
// }

int main()
{
    string filename = "data.csv";

    vector<pair<string, long long>> data = readData(filename);
    vector<double> z = zNormalization(data);
    // vector<long long> minMax = minMaxNorm(data);
    // vector<long long> decimal = decimalNorm(data);

    // for (long long i = 0; i < data.size(); i++)
    // {
    //     // cout << i + 1 << " " << data[i].first << " " << data[i].second << " " << z[i] << " " << minMax[i] << " " << decimal[i] << endl;
    //     cout << i + 1 << " " << data[i].first << " " << data[i].second << " " << z[i]<<endl;
    // }

    ofstream fout;
    fout.open("output.csv", ios::out | ios::app);
    for (long long i = 0; i < data.size(); i++)
    {
        fout << i + 1 << " " << data[i].first << " " << data[i].second << " " << z[i]<<endl;
    }

    cout<<"completed\n";
    
}