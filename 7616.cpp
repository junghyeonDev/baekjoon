// 입력 데이터의 형식과 범위가 깔끔하지 않아서 좋은 문제가 아니라고 판단됨

// https://www.acmicpc.net/problem/7616
// 교실로 가는 길
// 최대 유량 + 정점 분할
// 정점의 수가 최대 5000개로 매우 크고 정점 분할까지 필요하므로
// 메모리 초과를 방지하기 위해 많은 부분이 생략되어있음

#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
#include <memory.h>

struct Edge {
    int to, capacity, reverse;
};

// node : n -> node_in : 2 * n, node_out : 2 * n + 1
#define MAX (5000 + 1)
#define NODE (MAX * 2)
#define SOURCE 1
#define SINK 2
using namespace std;
int K, N; // K : 찾아야하는 경로의 수, N : 교차로의 수
int parent[NODE];
vector<Edge> graph[NODE];

void add_edge(int from, int to) {
    graph[from].push_back({to, 1, int(graph[to].size())});
    graph[to].push_back({from, 0, int(graph[from].size()) - 1});
}

int maximum_flow(int source, int sink) {
    int path[NODE] = {0};
    int total_flow = 0;
    while(true) {
        memset(parent, -1, sizeof(parent)); // 노드가 1 부터이므로 0 으로 초기화해도 괜찮음
        queue<int> q;
        q.push(source);
        while(!q.empty() && parent[sink] == -1) {
            int cur = q.front();
            q.pop();
            for(int idx = 0; idx < graph[cur].size(); idx++) {
                Edge &edge = graph[cur][idx];                
                int next = edge.to;
                int capacity = edge.capacity;
                int reverse = edge.reverse;
                if(parent[next] == -1 && capacity > 0) {
                    q.push(next);
                    parent[next] = cur;
                    path[next] = idx;
                }
            }
        }
        if(parent[sink] == -1) {
            break;
        }
        for(int p = sink; p != source; p = parent[p]) {
            Edge &edge = graph[parent[p]][path[p]];
            edge.capacity--;
            graph[p][edge.reverse].capacity++;
        }
        total_flow++;
    }
    return total_flow;
}

int main() {
	// cin.tie(NULL);
	// cout.tie(NULL);
	// ios_base::sync_with_stdio(false);

    for(int tc = 1; true; tc++) {
        for(int i = 0; i < NODE; i++) {
            graph[i].clear();
        }
        scanf("%d %d", &K, &N);
        if(K == 0 && N == 0) {
            break;
        }
        for(int i = 1; i <= N; i++) {
            add_edge(2 * i, 2 * i + 1);
            int n; char sp;
            do {
                scanf("%d%c", &n, &sp);
                add_edge(2 * i + 1, 2 * n);
            } while(sp != '\n');
        }
        int source_out = 2 * SOURCE + 1;
        int sink_in = 2 * SINK;
        printf("Case %d:\n", tc);
        if(maximum_flow(source_out, sink_in) < K) {
            printf("Impossible\n\n");
            continue;
        }
        for(int i = 0; i < K; i++) { // path K 번 출력
            int cur = source_out;
            while(cur / 2 != SINK) {
                if(cur % 2 == 1) {
                    printf("%d ", cur / 2);
                } else {
                    cur++;
                    continue;
                }
                for(Edge &edge : graph[cur]) {
                    if(edge.to / 2 != cur / 2 && edge.capacity == 0) {
                        edge.capacity = 1;
                        cur = edge.to;
                        break;
                    }
                }
            }
            printf("%d\n", SINK);
        }
        printf("\n");
    }
    return 0;
}