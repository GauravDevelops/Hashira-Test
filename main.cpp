#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>
#include "json.hpp"
using json = nlohmann::json;
using namespace std;

long long decode(const string& val, int base) {
    long long res = 0; for (char c : val) {
        int d = isdigit(c) ? c-'0' : c-'a'+10; res = res*base+d;
    } return res;
}

int main() {
    json d; ifstream("input.json") >> d;
    int k = d["keys"]["k"];
    vector<pair<long long, long long>> pts;

    for (int i=1;pts.size()<k; ++i) {
        string x = to_string(i); if (!d.contains(x)) continue;
        int b = stoi(d[x]["base"].get<string>());
        string v = d[x]["value"].get<string>();
        pts.push_back({i, decode(v, b)});
    }
    long double c = 0;

    for (int j=0;j<k; ++j) {
        long double t = pts[j].second;
        for (int i=0; i<k; ++i) if(i!=j)
            t *= -(long double)pts[i].first / (pts[j].first-pts[i].first);
        c += t;
    }
    cout << round(c) << endl;
}