// https://www.acmicpc.net/problem/13913
// 숨바꼭질 4
// bfs

#include <iostream>
#include <queue>
#include <stack>
using namespace std;
int N, K;
int visited[100001];
int tracking[100001];

void bfs() {
    queue<pair<int,int>> q; // pos, time
    q.push({N, 1}); // 1 로 시작(visited)
    while(!q.empty()) {
        pair<int,int> p = q.front();
        q.pop();
        int pos = p.first, time = p.second;
        if(pos == K) {
            break;
        }
        if(pos <= 100000 / 2 && !visited[pos * 2]) {
            q.push({pos * 2, time + 1});
            visited[pos * 2] = time + 1;
            tracking[pos * 2] = pos;
        }
        if(pos < 100000 && !visited[pos + 1]) {
            q.push({pos + 1, time + 1});
            visited[pos + 1] = time + 1;
            tracking[pos + 1] = pos;
        }
        if(pos > 0 && !visited[pos - 1]) {
            q.push({pos - 1, time + 1});
            visited[pos - 1] = time + 1;
            tracking[pos - 1] = pos;
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> K;

    bfs();

    int cur = K;
    stack<int> track;
    while(cur != N) {
        track.push(cur);
        cur = tracking[cur];
    }
    track.push(cur);
    cout << (visited[K] > 0 ? visited[K] - 1 : 0) << '\n'; // 1 로 시작(visited)
    while(!track.empty()) {
        cout << track.top() << ' ';
        track.pop();
    }
    return 0;
}