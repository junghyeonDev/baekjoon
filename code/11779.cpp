// https://www.acmicpc.net/problem/11779
// 최소비용 구하기 2
// 다익스트라
// 1916 코드에서 tracking 추가

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#define INF 1000000000
using namespace std;

typedef struct edge {
    int end, weight;
    bool operator<(const struct edge& e) const {
        return weight > e.weight;
    }
} Edge;

vector<Edge> adj[1001];
int N, M, start, end;
int dist[1001];
int tracking[1001];

void dijkstra() {
    priority_queue<Edge> pq;
    dist[start] = 0;
    // visited[start] = true;
    pq.push({start, dist[start]});
    while(!pq.empty()) {
        Edge min_edge = pq.top();
        pq.pop();
        int cur = min_edge.end; // 현재 정점
        int cur_weight = min_edge.weight; // 이전 정점에서 현재 정점으로의 가중치
        // printf("pop(): %d,%d\n",cur, cur_weight);
        // visited[cur] = true;
        if(dist[cur] < cur_weight) { // 갱신할 필요x
            continue;
        }
        for(Edge e : adj[cur]) { // 현재 정점의 인접 정점에 대해
            int end = e.end;
            int weight = e.weight;
            if(cur_weight + weight < dist[end]) { // 갱신
                dist[end] = cur_weight + weight;
                pq.push({end, dist[end]});
                tracking[end] = cur;
                // printf("pq.push({%d,%d,%d})\n", cur, end, dist[end]);
            }
        }
    }

}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < M; i++) {
        int from, to, weight;
        cin >> from >> to >> weight; // 0 <= weight < 100
        if(from == to) {
            continue;
        }
        adj[from].push_back({to, weight});
    }
    cin >> start >> ::end;

    fill(dist, dist + N + 1, INF); // distance 초기값은 INF
    dijkstra();

    stack<int> track;
    int cur = ::end;
    while(cur != start) {
        track.push(cur);
        cur = tracking[cur];
    }
    track.push(start);

    cout << dist[::end] << '\n';
    cout << track.size() << '\n';
    while(!track.empty()) {
        cout << track.top() << ' ';
        track.pop();
    }
    return 0;
}