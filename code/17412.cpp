// https://www.acmicpc.net/problem/17412
// 도시 왕복하기 1
// 최대 유량

#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
#include <memory.h>
#define NODE 401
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
        adj[from].push_back(to);
        adj[to].push_back(from);// 가상의 역방향 간선이 존재할 때 새로운 경로를 탐색하기 위해 필요
        capacity[from][to] = 1;
        // capacity[to][from] 은 단방향 간선이므로 capacity 가 0
    }
    cout << maximum_flow(SOURCE, SINK);
    return 0;
}