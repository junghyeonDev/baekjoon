// https://www.acmicpc.net/problem/17071
// 숨바꼭질 5
// bfs
// visited 배열을 홀짝으로 나누는 이유는 +1,-1 방향으로 왔다갔다 이동할 수 있으므로 t 의 홀짝에 의미가 있기 때문

#include <iostream>
#include <queue>
#include <memory.h>
using namespace std;
int N, K, result = -1;
int visited[2][500001]; // visited[홀짝][위치]

bool valid_location(int x) {
    return (0 <= x && x <= 500000);
}

void bfs() {
    memset(visited, -1, sizeof(visited));
    queue<pair<int,int>> q; // <time,location>
    q.push({0, N}); // 0 초에 N 에서 시작
    while(!q.empty()) {
        pair<int,int> p = q.front();
        q.pop();
        int t = p.first, x = p.second;
        if(!valid_location(x) || visited[t % 2][x] != -1) {
            continue;
        }
        // printf("t : %d, x : %d\n", t, x);
        visited[t % 2][x] = t; // x 에 도달하는 최소 시간
        q.push({t + 1, x - 1});
        q.push({t + 1, x + 1});
        q.push({t + 1, x * 2});
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> K;
    bfs();
    int cur = K, t = 0;
    while(true) {
        cur += t;
        if(cur > 500000) {
            break;
        }
        if(visited[t % 2][cur] != -1 && visited[t % 2][cur] <= t) {
            result = t;
            break;
        }
        t++;
    }
    cout << result;
    return 0;
}