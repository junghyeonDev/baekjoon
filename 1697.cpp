// https://www.acmicpc.net/problem/1697
// 숨바꼭질
// bfs

#include <iostream>
#include <queue>
using namespace std;
int N, K;
int fatest_time;
int visited[100001];

void bfs() {
    queue<pair<int,int>> q; // pos, time
    q.push({N, 0});
    while(!q.empty()) {
        pair<int,int> p = q.front();
        q.pop();
        int pos = p.first, time = p.second;
        visited[pos] = 1;
        if(pos == K) {
            fatest_time = time;
            break;
        }
        if(pos <= 100000 / 2 && !visited[pos * 2]) {
            q.push({pos * 2, time + 1});
        }
        if(pos < 100000 && !visited[pos + 1]) {
            q.push({pos + 1, time + 1});
        }
        if(pos > 0 && !visited[pos - 1]) {
            q.push({pos - 1, time + 1});
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> K;
    bfs();
    cout << fatest_time;
    return 0;
}