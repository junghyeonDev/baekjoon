// https://www.acmicpc.net/problem/1360
// 되돌리기
// 구현
// history 를 vector 에 저장, N <= 50 완전 탐색 구현
// N 이 커질 경우 binary search 필요

#include <iostream>
#include <vector>
using namespace std;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    int N, t, t_in;
    string op, c;
    vector<pair<string,int>> v;
    v.push_back({"", 0});
    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> op;
        if(op == "type") {
            cin >> c >> t;
            v.push_back({v.back().first + c, t});
        } else {
            cin >> t_in >> t;
            int idx = 0;
            while(idx + 1 < v.size() && t - t_in > v[idx + 1].second) {
                idx++;
            }
            v.push_back({v[idx].first, t});
        }
    }
    cout << v.back().first;
}