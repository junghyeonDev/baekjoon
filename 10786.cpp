// https://www.acmicpc.net/problem/10786
// Catering
// 최대 유량, 최소 비용 최대 유량, 정점 분할 + 테크닉
// 1(company, source) -> 2~N+1(client) -> N+2(sink)
// 각 client 에는 하나의 katering team 만 방문 가능 -> 정점 분할
// 모든 정점을 강제로 방문하게 만드는 테크닉
//  - 정점 분할 시 cost 를 cost - (cost 에 영향을 받지 않는 큰 값) 으로 설정
//  - SPFA 에서 sink 보다 방문하지 않은 정점을 방문하는 것이 더 짧은 거리(음의 가중치)가 됨
// 모든 팀을 파견할 필요는 없으므로 company -> sink, cost 0 연결

#include <iostream>
#include <algorithm>
#include <queue>
#include <vector>
#define NODE 2 * (100 + 2 + 1)
#define INF 100'000'000'000LL // 1e11
#define LARGE 1'000'000'000LL // 1e9
using namespace std;

struct Edge {
    int to;
    long long capacity, cost, flow;
    Edge* reverse;
    Edge(long long to, long long capacity, long long cost, long long flow = 0) : to(to), capacity(capacity), cost(cost), flow(flow) {}
    long long residual() const { return capacity - flow; }
    long long add_flow(long long amount) {
        flow += amount;
        reverse->flow -= amount;
        return cost * amount;
    }
}; vector<Edge*> adj[NODE];

int N, K, vertex, source, sink;

int in(int idx) { return idx * 2; }

int out(int idx) { return idx * 2 + 1; }

void add_edge(int from, int to, long long capacity, long long cost) {
    Edge* forward = new Edge(to, capacity, cost);
    Edge* backward = new Edge(from, 0, -cost);
    forward->reverse = backward;
    backward->reverse = forward;
    adj[from].push_back(forward);
    adj[to].push_back(backward);
}

long long MCMF(int source, int sink) {
    long long total_cost = 0;
    while(true) {
        vector<int> parent(vertex, -1);
        vector<Edge*> edge_parent(vertex);
        vector<bool> in_queue(vertex, false);
        vector<long long> dist(vertex, INF);
        queue<int> q;
        q.push(source);
        dist[source] = 0;
        in_queue[source] = true;
        while(!q.empty()) {
            int cur = q.front();
            q.pop();
            in_queue[cur] = false;
            for(Edge *(&e) : adj[cur]) {
                int next = e->to;
                if(e->residual() > 0 && dist[next] > dist[cur] + e->cost) {
                    dist[next] = dist[cur] + e->cost;
                    parent[next] = cur;
                    edge_parent[next] = e;
                    if(!in_queue[next]) {
                        q.push(next);
                        in_queue[next] = true;
                    }
                }
            }
        }
        if(parent[sink] == -1) {
            break;
        }
        long long additional_flow = 1; // 정점 분할에 의해 additional_flow 1 고정
        for(int p = sink; p != source; p = parent[p]) {
            Edge *(&e) = edge_parent[p];
            total_cost += e->add_flow(additional_flow);
        }
    }
    return total_cost;
}

int main() {
    cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> K;
    vertex = 2 * (N + 2 + 1);
    source = 0, sink = N + 2;
    for(int i = 1; i <= N; i++) {
        for(int j = i + 1; j <= N + 1; j++) {
            long long cost;
            cin >> cost;
            add_edge(out(i), in(j), 1, cost); // i -> j, moving cost
        }
    }
    add_edge(out(source), in(1), INF, 0); // source -> company
    add_edge(in(1), out(1), K, 0); // 정점 분할, company, K katering teams
    for(int i = 2; i <= N + 1; i++) {
        add_edge(in(i), out(i), 1, -LARGE); // 정점 분할, client
        add_edge(out(i), in(sink), INF, 0); // client -> sink
    }
    add_edge(out(1), in(sink), INF, 0); // 모든 팀을 파견할 필요는 없음
    cout << MCMF(out(source), in(sink)) + N * LARGE;
}