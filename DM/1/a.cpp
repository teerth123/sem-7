//normalization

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
        //skip header
    }

    while (getline(file, line))
    {
        stringstream ss(line); 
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
            // cout<<"error found "<<row[5]<<endl;
        }
    }
    return data;
}

vector<double> decimalNorm(vector<pair<string, long long>> &data)
{
    vector<double> res;
    auto maxIt = max_element(data.begin(), data.end(),
                             [](const pair<string,long long> &a, const pair<string,long long> &b){
                                 return a.second < b.second;
                             });
    long long maxi = maxIt->second;
    int j = to_string(maxi).size();

    for(auto &it : data){
        double ans = (double)it.second / pow(10.0, j);
        ans = round(ans * 10000) / 10000;
        res.push_back(ans);
    }
    return res;
}

vector<double> zScoreNorm(vector<pair<string, long long>> &data)
{
    vector<double> res;
    double sum = 0;
    for (auto &it : data) sum += it.second;
    double mean = sum / data.size();

    double var = 0;
    for (auto &it : data) var += (it.second - mean) * (it.second - mean);
    var /= data.size();
    double stddev = sqrt(var);

    for (auto &it : data){
        double ans = (it.second - mean) / stddev;
        ans = round(ans * 10000) / 10000;
        res.push_back(ans);
    }
    return res;
}

vector<double> minMaxNorm(vector<pair<string, long long>> &data, double new_min=0, double new_max=1)
{
    vector<double> res;
    auto [minIt, maxIt] = minmax_element(data.begin(), data.end(),
                             [](const pair<string,long long> &a, const pair<string,long long> &b){
                                 return a.second < b.second;
                             });
    long long minv = minIt->second;
    long long maxv = maxIt->second;

    for(auto &it : data){
        double ans = ((double)(it.second - minv) / (maxv - minv)) * (new_max - new_min) + new_min;
        ans = round(ans * 10000) / 10000;
        res.push_back(ans);
    }
    return res;
}

int main()
{
    string filename = "data.csv";
    vector<pair<string, long long>> data = readData(filename);

    vector<double> dec = decimalNorm(data);
    vector<double> z = zScoreNorm(data);
    vector<double> minMax = minMaxNorm(data, 0, 1);

    ofstream fout;
    fout.open("output.csv", ios::out | ios::app);
    for (long long i = 0; i < data.size(); i++)
    {
        fout << i + 1 << " " << data[i].first << " " << data[i].second 
             << " " << dec[i] << " " << z[i] << " " << minMax[i] << endl;
    }

    cout<<"completed\n";
}
