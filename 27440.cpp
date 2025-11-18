// https://www.acmicpc.net/problem/27440
// 1로 만들기 3
// bfs
// N 이 매우 크므로 N -> 1 bfs

#include <iostream>
#include <queue>
#include <unordered_map>
using namespace std;
long long N;
unordered_map<long long,int> visited;

void bfs() {
    queue<long long> q;
    q.push(N);
    visited[N] = 1;
    while(!q.empty()) {
        long long cur = q.front();
        q.pop();
        if(cur == 1) {
            return;
        }
        if(cur % 3 == 0 && !visited[cur / 3]) {
            visited[cur / 3] = visited[cur] + 1;
            q.push(cur / 3);
        }
        if(cur % 2 == 0 && !visited[cur / 2]) {
            visited[cur / 2] = visited[cur] + 1;
            q.push(cur / 2);
        }
        if(!visited[cur - 1]) {
            visited[cur - 1] = visited[cur] + 1;
            q.push(cur - 1);
        }
    }
}

int main() {
    cin >> N;
    bfs();
    cout << visited[1] - 1 << '\n';
}