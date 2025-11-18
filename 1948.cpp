// https://www.acmicpc.net/problem/1948
// 임계경로
// 위상 정렬, 방향 비순환 그래프
// 위상 정렬 각 정점을 방문과 동시에 S 에서 각 zero_in_degree 에 도착하는 최대 소요 시간(max_cost) 계산
// max_cost 를 도태로 E -> S 까지 역방향 추적하여 max_cost 의 변화량 == edge.weight 인 edge 의 수 count
// 이때, 각 edge 는 한 번씩만 count 되어야하므로 edge.weight = 0 으로 초기화 및 weight != 0 인 edge 만 count

#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;

struct Edge {
    int to, weight;
};

int N, M, S, E, count_edge;
int in_degree[10001], max_cost[10001];
priority_queue<int, vector<int>, greater<int>> zero_in_degree;
vector<Edge> adj[10001], adj_reverse[10001];

void topological_sort() {
    for(int i = 1; i <= N; i++) {
        if(in_degree[i] == 0) {
            zero_in_degree.push(i);
        }
    }
    while(!zero_in_degree.empty()) {
        int cur = zero_in_degree.top();
        for(Edge &edge : adj_reverse[cur]) {
            int before = edge.to;
            max_cost[cur] = max(max_cost[cur], max_cost[before] + edge.weight);
        }
        zero_in_degree.pop();
        for(Edge &edge : adj[cur]) {
            int next = edge.to;
            in_degree[next]--;
            if(in_degree[next] == 0) {
                zero_in_degree.push(next);
            }
        }
    }
}

void tracking() {
    queue<int> q;
    q.push(E);
    while(!q.empty()) {
        int cur = q.front();
        q.pop();
        for(Edge &edge : adj_reverse[cur]) {
            if(edge.weight == 0) { // 중복 count 방지
                continue;
            }
            int before = edge.to;
            if(max_cost[cur] == max_cost[before] + edge.weight) {
                count_edge++;
                q.push(before);
                edge.weight = 0; // 중복 count 방지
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
        cin >> from >> to >> weight;
        adj[from].push_back({to, weight});
        adj_reverse[to].push_back({from, weight});
        in_degree[to]++;
    }
    cin >> S >> E;
    topological_sort();
    tracking();
    cout << max_cost[E] << '\n' << count_edge;
    return 0;
}