// https://www.acmicpc.net/problem/25585
// 86 ─에이티식스─ 1
// 브루트포스
// target 의 수가 최대 10, 10! = 3628800 이므로 next_permutation 사용
// target 의 수가 0 인 경우는 따로 처리

#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>
#define INF 1e9
using namespace std;

struct Point {
    int x, y;
};

bool valid = true;
int N, map[100][100], result = INF, cnt;
Point attacker;
vector<int> cost_attacker, order;
vector<Point> target;
vector<vector<int>> cost;

void solve() {
    cnt = target.size();
    if(cnt == 0) {
        result = 0;
        return;
    }
    for(int i = 0; i < cnt; i++) {
        Point &t1 = attacker, &t2 = target[i];
        if((t1.x + t1.y) % 2 != (t2.x + t2.y) % 2) {
            valid = false;
            return;
        }
        cost_attacker.push_back(max(abs(t1.x - t2.x), abs(t1.y - t2.y)));
    }
    cost.assign(cnt, vector<int>(cnt, 0));
    for(int i = 0; i < cnt; i++) {
        for(int j = 0; j < cnt; j++) {
            if(i == j) {
                continue;
            }
            Point &t1 = target[i], &t2 = target[j];
            if((t1.x + t1.y) % 2 != (t2.x + t2.y) % 2) {
                valid = false;
                return;
            }
            cost[i][j] = cost[j][i] = max(abs(t1.x - t2.x), abs(t1.y - t2.y));
        }
    }
    for(int i = 0; i < cnt; i++) {
        order.push_back(i);
    }
    do {
        int total_cost = cost_attacker[order[0]];
        for(int i = 0; i < cnt - 1; i++) {
            total_cost += cost[order[i]][order[i + 1]];
        }
        result = min(result, total_cost);
    } while(next_permutation(order.begin(), order.end()));
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            cin >> map[i][j];
            if(map[i][j] == 1) {
                target.push_back({i, j});
            } else if(map[i][j] == 2) {
                attacker = {i, j};
            }
        }
    }
    solve();
    if(!valid) {
        cout << "Shorei";
        return 0;
    }
    cout << "Undertaker\n" << result;
    return 0;
}