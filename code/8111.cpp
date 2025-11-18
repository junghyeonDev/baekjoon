// https://www.acmicpc.net/problem/8111
// 0과 1
// bfs
// N 으로 나누어 떨어지는지 여부가 중요하므로 나머지만 저장
// 나누어 떨어지는 수에 도달 시 tracking 하여 경로 출력

#include <iostream>
#include <queue>
#include <string>
#include <algorithm>
#include <memory.h>
using namespace std;
int T, N, visited[20000], tracking[20000]; // visited : 나머지, tracking : '0' or '1'

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int t = 0; t < T; t++) {
        memset(visited, 0, sizeof(visited));
        memset(tracking, 0, sizeof(tracking));
        cin >> N;
        queue<int> q; // 나머지만 저장
        q.push(1);
        visited[1] = -1;
        while(!q.empty()) {
            int cur = q.front();
            if(cur == 0) {
                break;
            }
            int adj[2] = {cur * 10 % N, (cur * 10 + 1) % N};
            q.pop();
            for(int i = 0; i < 2; i++) {
                int next = adj[i];
                if(!visited[next]) {
                    visited[next] = cur;
                    tracking[next] = '0' + i;
                    q.push(next);
                }
            }
        }
        string result;
        int cur = 0;
        while(visited[cur] != -1) {
            result += tracking[cur];
            cur = visited[cur];
        }
        result += "1"; // bfs 탐색을 1 에서 시작
        reverse(result.begin(), result.end());
        cout << result << '\n';
    }
    return 0;
}