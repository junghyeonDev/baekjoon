// https://www.acmicpc.net/problem/6086
// 최대 유량
// 최대 유량(Maximum Flow)(=네트워크 플로우(Network Flow)), 에드몬드-카프(Edmonds-Karp) 알고리즘

#include <iostream>
#include <queue>
#include <vector>
#include <memory.h>
#define MAX 52 // 'A' ~ 'Z', 'a' ~ 'z'
#define INF 1e9
using namespace std;
int N;
int capacity[MAX][MAX]; // 최대 용량, bfs 에서는 adj
int flow[MAX][MAX]; // 실제 유량
int parent[MAX]; // 증가경로(residual capacity)를 찾으면서 visited, 찾은 후 역추적으로 활용

int to_index(char c) {
    return c - (c < 'a' ? 'A' : 'a' - MAX / 2);
}

// get maximum flow from source to sink
// 에드몬드-카프(Edmonds-Karp) 알고리즘
int maximum_flow(int source, int sink) {
    memset(flow, 0, sizeof(flow)); // unnecassary, 의미상
    int total_flow = 0;
    while(true) { // source -> sink 로 더 이상 유량을 흘려보낼 수 없을 때까지
        memset(parent, -1, sizeof(parent)); // visited, tracking 초기화
        queue<int> q; // bfs
        q.push(source);
        while(!q.empty() && parent[sink] == -1) { // sink 에 도달할 때까지 bfs
            int cur = q.front();
            q.pop();
            for(int next = 0; next < MAX; next++) {
                // 잔여 용량(residual capacity) > 0 && not visited
                if(capacity[cur][next] - flow[cur][next] > 0 && parent[next] == -1) {
                    q.push(next);
                    parent[next] = cur;
                }
            }
        }
        if(parent[sink] == -1) { // soucre -> sink 경로x
            break;
        }
        int additional_flow = INF; // 찾아낸 경로 중 최소 잔여 용량
        for(int p = sink; p != source; p = parent[p]) { // sink -> soucre 로 tracking 하며
            additional_flow = min(additional_flow, capacity[parent[p]][p] - flow[parent[p]][p]); // 최소 잔여 용량 계산
        }
        for(int p = sink; p != source; p = parent[p]) { // 다시 순회하며
            flow[parent[p]][p] += additional_flow; // 최소 잔여 용량만큼 유량 추가
            flow[p][parent[p]] -= additional_flow; // 용량이 0 인 가상의 간선에 -additional_flow 의 유량이 흐른다고 간주(핵심)
        }
        total_flow += additional_flow;
    }
    return total_flow;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(capacity, 0, sizeof(capacity)); // unnecassary
    cin >> N;
    for(int i = 0; i < N; i++) {
        char from, to;
        int weight;
        cin >> from >> to >> weight;
        capacity[to_index(from)][to_index(to)] += weight;
        capacity[to_index(to)][to_index(from)] += weight;
    }
    cout << maximum_flow(to_index('A'), to_index('Z'));
    return 0;
}