// https://www.acmicpc.net/problem/14261
// 적군을 막아라
// 

#include <iostream>
#include <algorithm>
#include <queue>
#include <vector>
#define MAX 101
#define NODE MAX * 2
#define INF 1e9
using namespace std;
int N, M, K, vertex, need[MAX];

struct Edge {
	int to, capacity, flow;
    Edge* reverse;
    Edge(int to, int capacity, int flow = 0) : to(to), capacity(capacity), flow(flow) {}
    int residual() const { return capacity - flow; }
    void add_flow(int amount) {
        flow += amount;
        reverse->flow -= amount;
    }
}; vector<Edge*> adj[NODE];

int in(int node) {
	return node * 2;
}

int out(int node) {
	return node * 2 + 1;
}

void add_edge(int from, int to, int capacity) {
    Edge* forward = new Edge(to, capacity);
    Edge* backward = new Edge(from, 0);
    forward->reverse = backward;
    backward->reverse = forward;
    adj[from].push_back(forward);
    adj[to].push_back(backward);
}

int maximum_flow(int source, int sink) {
	int total_flow = 0;
	while(true) {
        vector<int> parent(vertex, -1);
        vector<Edge*> edge_parent(vertex);
        queue<int> q;
        q.push(source);
        while(!q.empty() && parent[sink] == -1) {
            int cur = q.front();
            q.pop();
            for(Edge *(&e) : adj[cur]) {
                int next = e->to;
                if(parent[next] == -1 && e->residual() > 0) {
                    q.push(next);
                    parent[next] = cur;
                    edge_parent[next] = e;
                }
            }
        }
        if(parent[sink] == -1) {
            break;
        }
        int additional_flow = INF;
        for(int p = sink; p != source; p = parent[p]) {
            additional_flow = min(additional_flow, edge_parent[p]->residual());
        }
        for(int p = sink; p != source; p = parent[p]) {
            Edge *(&e) = edge_parent[p];
            e->add_flow(additional_flow);
        }
        total_flow += additional_flow;
	}
	return total_flow;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	cin >> N >> M >> K;
	for(int i = 1; i <= N; i++) {
		cin >> need[i];
		add_edge(in(i), out(i), need[i]);
	}
	vertex = 2 * (N + 1);
	for(int i = 0; i < M; i++) {
		int A, B;
		cin >> A >> B;
		add_edge(out(A), in(B), INF);
		add_edge(out(B), in(A), INF);
	}
	cout << (maximum_flow(out(N), in(1)) <= K ? "YES" : "NO");
    return 0;
}