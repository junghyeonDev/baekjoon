// https://www.acmicpc.net/problem/2235
// GPS Encoding
// dp

#include <iostream>
#include <algorithm>
#include <string>
using namespace std;
string encode, code, dp[20];

string max_str(string s1, string s2) {
    if(s1 == "") {
        return s2;
    }
    if(s1.size() != s2.size()) {
        return s1.size() < s2.size() ? s1 : s2;
    }
    return s1 > s2 ? s1 : s2;
}

string get_dp(int idx) {
    if(idx >= code.size()) {
        return "";
    }
    string &ret = dp[idx];
    if(ret != "-1") {
        return ret;
    }
    ret = "";
    for(int i = 1; i <= 2; i++) {
        string s = code.substr(idx, i);
        int n = stoi(s);
        if(n < 26) {
            ret = max_str(ret, encode[n] + get_dp(idx + i));
        }
    }
    return ret;
}



int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    for(int t = 1; ; t++) {
        cin >> encode;
        if(encode == "#") {
            break;
        }
        cout << "Problem " << t << '\n';
        while(true) {
            fill(dp, dp + 20, "-1");
            cin >> code;
            if(code == "0") {
                break;
            }
            cout << get_dp(0) << '\n';
        }
        cout << '\n';
    }
    return 0;
}