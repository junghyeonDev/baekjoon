// https://www.acmicpc.net/problem/12852
// 1로 만들기 2
// bfs
// 1 에서 부터 bfs 및 역추적

#include <iostream>
#include <queue>
#define MAX 1000001
using namespace std;
int N, visited[MAX], tracking[MAX];

void bfs() {
    queue<int> q;
    q.push(1);
    visited[1] = 1;
    while(!q.empty()) {
        int cur = q.front();
        q.pop();
        int adj[3] = {3 * cur, 2 * cur, cur + 1};
        for(int next : adj) {
            if(next < MAX && !visited[next]) {
                q.push(next);
                visited[next] = visited[cur] + 1;
                tracking[next] = cur;
            }
            if(next == N) return;
        }
    }
}

int main() {
    cin >> N;
    bfs();
    cout << visited[N] - 1 << '\n';
    while(N != 1) {
        cout << N << ' ';
        N = tracking[N];
    }
    cout << 1;
}