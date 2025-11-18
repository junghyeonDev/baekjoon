// https://www.acmicpc.net/problem/2170
// 선 긋기
// 스위핑

#include <iostream>
#include <vector>
#include <algorithm>
#define INF (1e9 + 1)
using namespace std;
int N, result;
vector<pair<int,int>> v;

void sweeping() {
    sort(v.begin(), v.end()); // x 좌표가 작은 순서대로
    int x = -INF, y = -INF;
    for(pair<int,int> &p : v) { // 좌->우 스위핑
        int cur_x = p.first, cur_y = p.second;
        if(x == -INF) {
            x = cur_x;
            y = cur_y;
            continue;
        }
        if(cur_x > y) { // 이전 선과 연결 불가능
            result += y - x; // 길이 추가 후
            x = cur_x;
            y = cur_y;
            continue;
        }
        y = max(y, cur_y); // 이전 선과 연결
    }
    result += y - x; // 스위핑이 끝난 후의 길이 추가
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        int x, y;
        cin >> x >> y;
        v.push_back({x, y});
    }
    sweeping();
    cout << result;
    return 0;
}