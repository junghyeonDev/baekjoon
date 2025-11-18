// https://www.acmicpc.net/problem/9370
// 미확인 도착지
// 다익스트라
// 시행 착오
//  try1 : 다익스트라 후 각 목적지 후보에 대해 tracking 하며 간선 GH 를 사용하였는지 확인 -> TLE
//  try2 : 다익스트라 과정에서 pq 에서 각 정점이 나올 떄 최단 거리가 확정됨을 활용
//         visited 배열로 최단 거리가 확정되었는지 확인
//         각 정점의 최단 거리가 확정될 때 최단거리가 확정된 인접 노드 중 하나라도 아래 조건을 모두 만족하면 GH 간선을 사용한 것
//          1) 해당 간선을 사용 시 최단 거리이다.
//          2) 해당 간선이 GH 간선이거나 인접 노드의 최단 경로에 GH 간선이 이용되었다.
//  -> AC
// 다익스트라 3번(S, G, H) 하는 풀이도 존재

#include <iostream>
#include <algorithm>
#include <memory.h>
#include <queue>
#include <vector>
#define INF 1e9
using namespace std;

struct Edge {
    int to, weight;
    bool operator<(const Edge &e) const {
        return weight > e.weight;
    }
};

int TC, N, M, T, S, G, H;
int dist[2001], tracking[2001];
int visited[2001], GH_used[2001];
vector<int> dest, result;
vector<vector<Edge>> adj;

void dijkstra(int start) {
    priority_queue<Edge> pq;
    dist[start] = 0;
    pq.push({start, dist[start]});
    while(!pq.empty()) {
        Edge min_edge = pq.top();
        pq.pop();
        int cur = min_edge.to;
        int cur_weight = min_edge.weight;
        if(!visited[cur]) {
            visited[cur] = 1;
            int cur_GH_used = 0;
            for(Edge &e : adj[cur]) {
                int before = e.to;
                int before_weight = e.weight;
                if(!visited[before]) {
                    continue;
                }
                if((before == G && cur == H) || (before == H && cur == G)) {
                    cur_GH_used = 1;
                    break;
                }
                if(dist[before] + before_weight == dist[cur]) {
                    cur_GH_used = (cur_GH_used || GH_used[before]);
                }
            }
            GH_used[cur] = cur_GH_used;
        }
        if(dist[cur] < cur_weight) {
            continue;
        }
        for(Edge &e : adj[cur]) {
            int next = e.to;
            int weight = e.weight;
            if(cur_weight + weight < dist[next]) {
                dist[next] = cur_weight + weight;
                pq.push({next, dist[next]});
                tracking[next] = cur;
            }
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> TC;
    for(int tc = 0; tc < TC; tc++) {
        memset(tracking, 0, sizeof(tracking));
        memset(visited, 0, sizeof(visited));
        memset(GH_used, 0, sizeof(GH_used));
        dest.clear();
        result.clear();
        cin >> N >> M >> T; // 교차로, 도로, 목적지 후보
        cin >> S >> G >> H; // 출발지, G <-> H 가 최단 거리에 포함
        fill(dist, dist + N + 1, INF);
        adj.assign(N + 1, {});
        for(int i = 0; i < M; i++) {
            int from, to, weight;
            cin >> from >> to >> weight;
            adj[from].push_back({to, weight});
            adj[to].push_back({from, weight});
        }
        for(int i = 0; i < T; i++) {
            int d;
            cin >> d;
            dest.push_back(d);
        }
        dijkstra(S);
        for(int d : dest) {
            if(GH_used[d]) {
                result.push_back(d);
            }
        }
        sort(result.begin(), result.end());
        for(int n : result) {
            cout << n << ' ';
        }
        cout << '\n';
    }
    return 0;
}