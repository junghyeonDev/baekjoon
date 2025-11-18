// https://www.acmicpc.net/problem/5884
// 감시 카메라
// 기하학, 브루트포스
// 값의 범위가 커서 map 을 사용
// 모든 점이 가로선 혹은 세로선을 통과하므로 dfs 등으로도 풀이 가능

#include <iostream>
#include <unordered_map>
#include <vector>
using namespace std;

struct Point {
    int x, y;
} points[50000];

int N;
unordered_map<int,vector<int>> map_x, map_y;

bool solve() {
    // 가로선 3개 or 세로선 3개
    if(map_x.size() <= 3 || map_y.size() <= 3) {
        return true;
    }
    // 세로선 1개(x = line_x) + 가로선 2개
    for(auto &p : map_x) {
        int line_x = p.first, cnt = 0;
        vector<int> &list = p.second;
        for(int idx : list) {
            if(map_y[points[idx].y].size() == 1) {
                cnt++;
            }
        }
        if(map_y.size() - cnt <= 2) {
            return true;
        }
    }
    // 가로선 1개(y = line_y) + 세로선 2개
    for(auto &p : map_y) {
        int line_y = p.first, cnt = 0;
        vector<int> &list = p.second;
        for(int idx : list) {
            if(map_x[points[idx].x].size() == 1) {
                cnt++;
            }
        }
        if(map_x.size() - cnt <= 2) {
            return true;
        }
    }
    // 불가능
    return false;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> points[i].x >> points[i].y;
        map_x[points[i].x].push_back(i);
        map_y[points[i].y].push_back(i);
    }
    cout << (int)solve();
    return 0;
}