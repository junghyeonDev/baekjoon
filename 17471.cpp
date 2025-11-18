// https://www.acmicpc.net/problem/17471
// 게리맨더링
// 브루트포스, bfs, dfs, (비트마스킹)
// N <= 10 으로 1 << 10 의 가능성에 대해 각각 체크한다.
// ps. 게리맨더링은 특정 후보자나 정당에 유리하게 선거구를 획정하는 것을 의미한다.

#include <iostream>
#include <algorithm>
#include <cmath>
#include <queue>
#define INF 1e9
using namespace std;
int N, arr[11], adj[11][11], diff = INF;

int bfs(int start, int bit) {
    int visited[11] = {0, }, cnt = 0, type = (bool)(bit & (1 << start));
    queue<int> q;
    q.push(start);
    visited[start] = 1;
    cnt++;
    while(!q.empty()) {
        int cur = q.front(); q.pop();
        for(int next = 1; next <= N; next++) if((bool)(bit & (1 << next)) == type && adj[cur][next] && !visited[next]) {
            q.push(next);
            visited[next] = 1;
            cnt++;
        }
    }
    return cnt;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++)
        cin >> arr[i];
    for(int from = 1, cnt; from <= N; from++) {
        cin >> cnt;
        for(int i = 0, to; i < cnt; i++) {
            cin >> to;
            adj[from][to] = 1;
        }
    }
    for(int bit = 0; bit < (1 << (N + 1)); bit++) {
        int start_A = 0, start_B = 0, cnt_A = 0, cnt_B = 0, sum_A = 0, sum_B = 0;
        for(int node = 1; node <= N; node++) {
            if(bit & (1 << node)) { // A
                start_A = node;
                cnt_A++;
                sum_A += arr[node];
            } else { // B
                start_B = node;
                cnt_B++;
                sum_B += arr[node];
            }
        }
        if(!cnt_A || !cnt_B) continue;
        if(bfs(start_A, bit) == cnt_A && bfs(start_B, bit) == cnt_B)
            diff = min(diff, abs(sum_A - sum_B));
    }
    cout << (diff == INF ? -1 : diff);
	return 0;
}