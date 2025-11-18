// https://www.acmicpc.net/problem/2316
// 도시 왕복하기 2
// 최대 유량 + 정점 분할 테크닉
// 정점 분할 : 하나의 노드를 상태에 따라 여러 개로 쪼갬
// 본 문제에서는 이미 증가경로에 포함된 정점을 다른 증가경로에 사용할 수 없다는 조건 하에 최대 유량을 구해야 한다.
// 하나의 정점을 IN 정점과 OUT 정점으로 분할하여 IN->OUT 간선의 용량을 1 로 설정한다. (추가로 기존의 간선의 용량은 INF 로 변경할 수 있다)
// 기존의 최대 유량 알고리즘에서 1 -> 3 -> 2 와 1 -> 4 -> 2 는 서로 다른 증가경로로 간주되지만,
// capacity[1_in][1_out] = 1 에 의해 하나의 증가경로만 존재할 수 있다.
// 문제 상황에 따라서 셋 이상의 노드로도 분할 할 수 있겠다.
// 물리학에서 System(계)'s Net Force = 0 인 상황과 비슷하게 느껴지는 신박한 테크닉이다.

#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
#include <memory.h>
// node : n -> node_in : 2 * n, node_out : 2 * n + 1
#define MAX (400 + 1) // 정점 분할 전 node : 1 ~ 400
#define NODE (MAX * 2) // 정점 분할 후 node : 2 ~ 801
#define INF 1e9
#define SOURCE 1
#define SINK 2
using namespace std;
int N, P;
int capacity[NODE][NODE];
int flow[NODE][NODE];
int parent[NODE];
vector<int> adj[NODE];

int maximum_flow(int source, int sink) {
    memset(flow, 0, sizeof(flow));
    int total_flow = 0;
    while(true) {
        memset(parent, -1, sizeof(parent)); // 노드가 1 부터이므로 0 으로 초기화해도 괜찮음
        queue<int> q;
        q.push(source);
        while(!q.empty() && parent[sink] == -1) {
            int cur = q.front();
            q.pop();
            for(int next : adj[cur]) {
                if(capacity[cur][next] - flow[cur][next] > 0 && parent[next] == -1) {
                    q.push(next);
                    parent[next] = cur;
                }
            }
        }
        if(parent[sink] == -1) {
            break;
        }
        int additional_flow = INF;
        for(int p = sink; p != source; p = parent[p]) {
            additional_flow = min(additional_flow, capacity[parent[p]][p] - flow[parent[p]][p]);
        }
        for(int p = sink; p != source; p = parent[p]) {
            flow[parent[p]][p] += additional_flow;
            flow[p][parent[p]] -= additional_flow;
        }
        total_flow += additional_flow;
    }
    return total_flow;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> P;
    for(int i = 0; i < P; i++) {
        int from, to;
        cin >> from >> to;
        int from_in = 2 * from, from_out = 2 * from + 1;
        int to_in = 2 * to, to_out = 2 * to + 1;
        // from_out -> to_in 연결
        adj[from_out].push_back(to_in);
        adj[to_in].push_back(from_out);
        capacity[from_out][to_in] = 1;
        // to_out -> from_in 연결
        adj[to_out].push_back(from_in);
        adj[from_in].push_back(to_out);
        capacity[to_out][from_in] = 1;
    }
    for(int node = 1; node <= N; node++) { // 정점 분할
        int node_in = 2 * node, node_out = 2 * node + 1;
        adj[node_in].push_back(node_out);
        adj[node_out].push_back(node_in);
        capacity[node_in][node_out] = 1; // 문제 조건 핵심
    }
    int source_out = 2 * SOURCE + 1;
    int sink_in = 2 * SINK;
    cout << maximum_flow(source_out, sink_in);
    return 0;
}