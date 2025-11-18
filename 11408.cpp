// https://www.acmicpc.net/problem/11408
// 열혈강호 5
// 최대 유량, 최소 비용 최대 유량
// 최대 유량과 동일하게 유량을 흘리되, 최단 경로(음의 가중치 포함, 벨만-포드 or SPFA) 사용
// node - 0 : source, 1~400 : employee, 401~800 : work, 801 : sink

#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
#include <memory.h>
#define MAX (400)
#define NODE ((MAX + 1) * 2)
#define SOURCE (0)
#define SINK (NODE - 1)
#define INF (1e9)
using namespace std;
int N, M;
// 에드몬드-카프
int capacity[NODE][NODE]; // 최대 용량
int flow[NODE][NODE]; // 실제 유량
int parent[NODE]; // visited + tracking
int cost[NODE][NODE]; // 간선 비용, 월급
vector<int> adj[NODE]; // 노드 번호 adj
// SPFA
bool in_queue[NODE]; // node 가 queue 안에 있는지
int dist[NODE];

// pair<최대 유량,최소 비용> 을 반환
pair<int,int> MCMF(int source, int sink) {
    memset(flow, 0, sizeof(flow));
	int total_flow = 0; // 총 유량
    int total_cost = 0; // 총 비용
    while(true) {
        memset(parent, -1, sizeof(parent));
        // SPFA 로 최단 경로 탐색
        memset(in_queue, false, sizeof(in_queue));
        fill(dist, dist + NODE, INF);
        queue<int> q;
        q.push(source);
        dist[source] = 0;
        in_queue[source] = true;
        while(!q.empty()) {
            int cur = q.front();
            q.pop();
            in_queue[cur] = false;
            for(int next : adj[cur]) { // 인접 노드에 대해
                // 여유 용량이 있고 거리가 단축될 때
                if(capacity[cur][next] - flow[cur][next] > 0 && dist[next] > dist[cur] + cost[cur][next]) {
                    dist[next] = dist[cur] + cost[cur][next]; // 다익스트라와 비슷
                    parent[next] = cur;
                    if(!in_queue[next]) { // queue 에 없으면
                        q.push(next); // 추가
                        in_queue[next] = true;
                    }
                }
            }
        }
        if(parent[sink] == -1) { // source -> sink 경로x
            break;
        }
        int additional_flow = INF; // 찾아낸 경로 중 최소 잔여 용량
        for(int p = sink; p != source; p = parent[p]) { // sink -> soucre 로 tracking 하며
            additional_flow = min(additional_flow, capacity[parent[p]][p] - flow[parent[p]][p]); // 최소 잔여 용량 계산
        }
        for(int p = sink; p != source; p = parent[p]) { // 다시 순회하며
            total_cost += additional_flow * cost[parent[p]][p]; // 각 간선의 additional_flow 에 대한 추가 비용
            flow[parent[p]][p] += additional_flow; // 최소 잔여 용량만큼 유량 추가
            flow[p][parent[p]] -= additional_flow; // 용량이 0 인 가상의 간선에 -additional_flow 의 유량이 흐른다고 간주(핵심)
        }
		total_flow += additional_flow;
    }
    return {total_flow, total_cost};
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	cin >> N >> M;
	for(int employee = 1; employee <= N; employee++) {
		// source -> employee 연결, 비용 0
		capacity[SOURCE][employee] = 1;
		adj[SOURCE].push_back(employee);
		adj[employee].push_back(SOURCE);
		int length;
		cin >> length;
		for(int i = 0; i < length; i++) {
			int work, salary;
			cin >> work >> salary;
			cost[employee][work + MAX] += salary; // 순방향
			cost[work + MAX][employee] -= salary; // 역방향
			capacity[employee][work + MAX] = 1; // 순방향 용량 1, 역방향 용량 0
			adj[employee].push_back(work + MAX);
			adj[work + MAX].push_back(employee);
		}
	}
	for(int work = 1; work <= M; work++) {
		// work -> SINK 연결, 비용 0
		capacity[work + MAX][SINK] = 1;
		adj[work + MAX].push_back(SINK);
		adj[SINK].push_back(work + MAX);
	}
	pair<int,int> result = MCMF(SOURCE, SINK);
	cout << result.first << '\n' << result.second;
    return 0;
}