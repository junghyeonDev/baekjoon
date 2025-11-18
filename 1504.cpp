// https://www.acmicpc.net/problem/1504
// 특정한 최단 경로
// 다익스트라(Dijkstra) 알고리즘 + priority queue

#include <iostream>
#include <queue>
#define INF 1000000000
using namespace std;

typedef struct edge {
    int end, weight;
    bool operator<(const struct edge& e) const {
        return weight > e.weight;
    }
} Edge;

int N, E, v1, v2;
vector<Edge> adj[801]; // adj[from] => map<to, weight>
int dist[801][3]; // for dijkstra, [0] : from 1, [1] : from N, [2] : from vi to v2

void dijkstra(int start, int type) {
    priority_queue<Edge> pq;
    dist[start][type] = 0;
    pq.push({start, dist[start][type]});
    while(!pq.empty()) {
        Edge min_edge = pq.top();
        pq.pop();
        int cur = min_edge.end;
        int cur_weight = min_edge.weight;
        if(dist[cur][type] < cur_weight) {
            continue;
        }
        for(Edge edge : adj[cur]) {
            if(cur_weight + edge.weight < dist[edge.end][type]) {
                dist[edge.end][type] = cur_weight + edge.weight;
                pq.push({edge.end, dist[edge.end][type]});
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    // input
    cin >> N >> E;
    for(int i = 0; i < E; i++) {
        int from, to, weight;
        cin >> from >> to >> weight;
        adj[from].push_back({to, weight});
        adj[to].push_back({from, weight});
    }
    cin >> v1 >> v2;
    
    // 다익스트라(Dijkstra)
    for(int i = 1; i <= N; i++) {
        for(int j = 0; j < 3; j++) {
            dist[i][j] = INF; // distance 초기값은 INF
        }
    }
    dijkstra(1, 0);
    dijkstra(N, 1);
    dijkstra(v1, 2);
    
    // conclusion
    int dist1, dist2, result = -1;
    if(dist[v2][2] != INF) {
        if(dist[v1][0] != INF && dist[v2][1] != INF) {
            dist1 = dist[v1][0] + dist[v2][1] + dist[v2][2];
            result = dist1;
        }
        if(dist[v2][0] != INF && dist[v1][1] != INF) {
            dist2 = dist[v2][0] + dist[v1][1] + dist[v2][2];
            if(result != -1 && dist2 < dist1) {
                result = dist2;
            }
        }
    }
    cout << result;
    return 0;
}