// https://www.acmicpc.net/problem/1327
// 소트 게임
// bfs, 해시를 사용한 집합과 맵

#include <iostream>
#include <algorithm>
#include <map>
#include <queue>
#include <vector>
using namespace std;
int N, K;
vector<int> start, end;
map<vector<int>,int> visited;
queue<vector<int>> q;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> K;
    for(int i = 0, n; i < N; i++) {
        cin >> n;
        start.push_back(n);
    }
    ::end = start;
    sort(::end.begin(), ::end.end());
    visited[start] = 1;
    q.push(start);
    while(!q.empty()) {
        vector<int> cur = q.front();
        q.pop();
        if(cur == ::end) break;
        for(int i = 0; i <= N - K; i++) {
            vector<int> next = cur;
            reverse(next.begin() + i, next.begin() + i + K);
            if(!visited[next]) {
                visited[next] = visited[cur] + 1;
                q.push(next);
            }            
        }
    }
    cout << visited[::end] - 1; // -1 포함
    return 0;
}