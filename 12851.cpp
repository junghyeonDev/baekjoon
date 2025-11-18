// https://www.acmicpc.net/problem/12851
// 숨바꼭질 2
// bfs

#include <iostream>
#include <queue>
using namespace std;
int N, K;
int fatest_time, num_case;
int visited[100001];
bool destiny_reached = false;

void bfs() {
    queue<pair<int,int>> q; // pos, time
    q.push({N, 0});
    while(!q.empty()) {
        pair<int,int> p = q.front();
        q.pop();
        int pos = p.first, time = p.second;
        visited[pos] = 1;
        if(pos == K) {
            if(!destiny_reached) {
                destiny_reached = true;
                fatest_time = time;
                num_case++;
            } else if(fatest_time == time) {
                num_case++;
            }
        }
        if(destiny_reached) {
            continue;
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
    cout << fatest_time << '\n' << num_case;
    return 0;
}