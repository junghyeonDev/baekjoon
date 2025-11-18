// https://www.acmicpc.net/problem/1753
// 최단경로
// 다익스트라(Dijkstra) 알고리즘
// adj map(서로 다른 두 정점에 여러 간선이 존재할 수 있으므로 최소값을 유지하기 위함)
// priority queue(정점의 수가 최대 20k)

// PS : map을 사용하는 것도 정답이지만 prioirty queue를 사용하였으므로
//      adj를 연결리스트로 구현하여도 from,to가 같은 간선 중 weight가
//      가장 작은 간선이 우선순위가 높으므로 상관없다.

#include <iostream>
#include <queue>
#include <map>
#define INF 1000000000
using namespace std;

typedef struct edge {
    int end, weight;
    bool operator<(const struct edge& e) const {
        return weight > e.weight;
    }
} Edge;

int V, E, K;
map<int,int> adj[20001]; // adj[from] => map<to, weight>
int dist[20001]; // for dijkstra

void dijkstra(int start) {
    priority_queue<Edge> pq;
    dist[start] = 0;
    pq.push({start, dist[start]});
    while(!pq.empty()) {
        Edge min_edge = pq.top();
        pq.pop();
        int cur = min_edge.end;
        int cur_weight = min_edge.weight;
        if(dist[cur] < cur_weight) {
            continue;
        }
        for(auto iter = adj[cur].begin(); iter != adj[cur].end(); iter++) {
            int end = iter->first;
            int weight = iter->second;
            if(cur_weight + weight < dist[end]) {
                dist[end] = cur_weight + weight;
                pq.push({end, dist[end]});
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    // input
    cin >> V >> E >> K;
    for(int i = 0; i < E; i++) {
        int from, to, weight;
        cin >> from >> to >> weight;
        map<int,int>::iterator iter = adj[from].find(to);
        if(iter == adj[from].end() || weight < iter->second) { // weight 최소값 갱신
            adj[from][to] = weight;
        }
    }
    
    // 다익스트라(Dijkstra)
    fill(dist, dist + V + 1, INF); // distance 초기값은 INF
    dijkstra(K);
    
    // conclusion
    for(int i = 1; i <= V; i++) {
        if(dist[i] == INF) {
            cout << "INF" << '\n';
        } else {
            cout << dist[i] << '\n';
        }
    }
    return 0;
}