// https://www.acmicpc.net/problem/1446
// 지름길
// 최단거리
// SPFA 사용

#include <iostream>
#include <queue>
#include <vector>
#define INF 1e5
using namespace std;

struct Edge {
    int to, weight;
};

int N, D, result;
int in_queue[10001];
int dist[10001];
vector<Edge> adj[10001];

int SPFA(int start, int end) {
    fill(dist, dist + 10001, INF);
    queue<int> q;
    q.push(start);
    dist[start] = 0;
    in_queue[start] = 1;
    while(!q.empty()) {
        int cur = q.front();
        q.pop();
        // printf("cur : %d\n", cur);
        in_queue[cur] = 0;
        for(auto &[next, weight] : adj[cur]) {
            // printf("next : %d, dist %d\n", next, dist[next]);
            if(dist[next] > dist[cur] + weight) {
                dist[next] = dist[cur] + weight;
                if(!in_queue[next]) {
                    q.push(next);
                    in_queue[next] = 1;
                }
            }
        }
    }
    return dist[D];
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> D;
    for(int i = 0; i < N; i++) {
        int from, to, weight;
        cin >> from >> to >> weight;
        adj[from].push_back({to, weight});
    }
    for(int i = 0; i < D; i++) {
        adj[i].push_back({i + 1, 1});
    }
    cout << min(D, SPFA(0, D));
    return 0;
}