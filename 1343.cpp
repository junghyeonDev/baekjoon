// https://www.acmicpc.net/problem/1343
// 폴리오미노
// 구현, 그리디

#include <iostream>
#include <string>
#include <vector>
using namespace std;
bool successed = true;
vector<pair<char,int>> result;

void print(int n) { // # of 'X'
    if(n % 2 != 0) {
        successed = false;
        return;
    }
    result.push_back({'A', 4 * (n / 4)});
    result.push_back({'B', n % 4});
}

int main() {
    string s;
    cin >> s;
    int cnt = 0;
    for(char c : s) {
        if(!successed) {
            break;
        }
        if(c == '.') {
            print(cnt);
            result.push_back({'.', 1});
            cnt = 0;
        } else {
            cnt++; // 'X'
        }
    }
    print(cnt);
    if(successed) {
        for(pair<char,int>& p : result) {
            for(int i = 0; i < p.second; i++) {
                cout << p.first;
            }
        }
    } else {
        cout << -1;
    }
    return 0;
}