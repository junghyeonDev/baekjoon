// https://www.acmicpc.net/problem/1031
// 스타 대결
// 최대 유량
// node - 0 : source, 1~50 : N, 51~100 : M, 101
// capacity 1 고정

#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
#include <memory.h>
#define MAX (50)
#define NODE ((MAX + 1) * 2)
#define SOURCE (0)
#define SINK (NODE - 1)
using namespace std;
int N, M, sum_N, sum_M;
int capacity[NODE][NODE];
int flow[NODE][NODE];
int parent[NODE]; // maximum_flow 및 change_flow 에 사용
vector<int> adj[NODE];

int maximum_flow(int source, int sink) {
    memset(flow, 0, sizeof(flow));
    int total_flow = 0;
    while(true) {
        memset(parent, -1, sizeof(parent));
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
        int additional_flow = 1; // 본 문제에서는 flow = 1 고정
        for(int p = sink; p != source; p = parent[p]) {
            flow[parent[p]][p] += additional_flow;
            flow[p][parent[p]] -= additional_flow;
        }
        total_flow += additional_flow;
    }
    return total_flow;
}

// 사전 순으로 앞서도록 바꿀 수 있는 경로가 존재하면 flow 를 변경
void change_flow(int from, int to) {
    memset(parent, -1, sizeof(parent));
    queue<int> q;
    q.push(from);
    while(!q.empty() && parent[to] == -1) {
        int cur = q.front();
        q.pop();
        for(int next : adj[cur]) {
            // 사전 순으로 앞서도록 할 수 없는 next 는 continue
            if(next < from || (cur == from && next < to)) {
                continue;
            }
            if(capacity[cur][next] - flow[cur][next] > 0 && parent[next] == -1) {
                q.push(next);
                parent[next] = cur;
            }
        }
    }
    if(parent[to] == -1) { // 사전 순으로 앞서는 새로운 경로x
        return;
    }
    int changed_flow = 1; // 변경된 flow 역시 1 고정
    flow[from][to] = flow[to][from] = 0; // 기존 flow 초기화
    for(int p = to; p != from; p = parent[p]) {
        flow[parent[p]][p] += changed_flow;
        flow[p][parent[p]] -= changed_flow;
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 1; i <= N; i++) { // 지민 팀
        adj[SOURCE].push_back(i);
        adj[i].push_back(SOURCE);
        cin >> capacity[SOURCE][i];
        sum_N += capacity[SOURCE][i];
    }
    for(int i = 1; i <= M; i++) { // 한수 팀
        adj[i + MAX].push_back(SINK);
        adj[SINK].push_back(i + MAX);
        cin >> capacity[i + MAX][SINK];
        sum_M += capacity[i + MAX][SINK];
    }
    for(int i = 1; i <= N; i++) { // 지민 팀 i 번 
        for(int j = 1; j <= M; j++) { // 한수 팀 j 번
            capacity[i][j + MAX] = 1; // 최대 경기 1(flow 고정)
            adj[i].push_back(j + MAX);
            adj[j + MAX].push_back(i);
        }
    }
    if(sum_N != sum_M) {
        cout << -1;
        return 0;
    }
    if(sum_N != maximum_flow(SOURCE, SINK)) {
        cout << -1;
        return 0;
    }
    // 사전 순으로 change_flow
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= M; j++) {
            if(flow[i][j + MAX]) {
                change_flow(i, j + MAX);
            }
        }
    }
    // 결과 출력
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= M; j++) {
            cout << flow[i][j + MAX];
        }
        cout << '\n';
    }
    return 0;
}