// https://www.acmicpc.net/problem/1608
// 스타 대회
// 강한 연결 요소
// 1608-1 : scc 처리 후 scc 의 각 노드로 진입하는 정점 중 하나라도 우승 불가능하면 그 scc 는 우승 가능함을 이용
//  - 아래 예외 케이스를 처리하기 위해 아래 코드에서의 4번 과정을 추가하였으므로 덜 직관적인 풀이라고 판단됨
// 예외 input (대회 사이트에서 제공하는 테스트 케이스 : tur2ocen.in)
// 6
// 0
// 3 1 4 6
// 3 1 2 4
// 0
// 4 1 2 3 4
// 2 1 4
// 1608-2 : 하나의 우승 가능 정점 node 에 대해 before->node 인 before 을 모두 우승 가능으로 처리
//  - 훨씬 직관적인 풀이, adj 와 각 정점이 든 vector 가 모두 오름차순임을 이용하여 시간복잡도도 낮음

// 1. 주어진 그래프에서 Tarjan 알고리즘으로 scc 확인
// 2. scc 관계에서 in_degree 가 0 인 scc 우승 가능
// 3. 위상 정렬 순서에 따라 각 scc 가 아래 조건을 만족하는 우승 가능
//  - scc_cur 에 포함된 각 노드를 node, before->node 노드에 대해 before 가 속한 scc 를 scc_before 라 할 때,
//    scc_cur != scc_before 이고 scc_before 가 우승 가능한 before 의 수가 이전 방문한 모든 scc 우승 가능한 정점의 수보다 적다면 scc_cur 은 우승 가능
// 4. 이후 우승 가능한 scc 중 가장 마지막으로 방문한 scc 보다 먼저 방문한 scc 는 모두 우승 가능으로 처리

#include <iostream>
#include <algorithm>
#include <memory.h>
#include <queue>
#include <stack>
#include <vector>
#define MAX 100001
using namespace std;
// input
int N;
vector<int> adj[MAX], adj_rev[MAX];
// SCC(Tarjan)
int id = 0, visited[MAX];
bool finished[MAX];
stack<int> s;
vector<vector<int>> scc_list;
// 위상 정렬
int scc_idx[MAX], initial_in_degree[MAX], in_degree[MAX];
vector<int> topological_order, scc_adj[MAX];
queue<int> zero_in_degree;
// output 관련
bool winnable[MAX];
vector<int> potential_winner;

int dfs(int node) {
    visited[node] = ++id;
    s.push(node);

    int parent = visited[node];
    for(int next : adj[node]) {
        if(!visited[next]) {
            parent = min(parent, dfs(next));
        } else if(!finished[next]) {
            parent = min(parent, visited[next]);
        }
    }

    if(parent == visited[node]) {
        vector<int> scc;
        while(true) {
            int node_scc = s.top();
            s.pop();
            scc.push_back(node_scc);
            finished[node_scc] = true;
            if(node_scc == node) {
                break;
            }
        }
        scc_list.push_back(scc);
    }
    return parent;
}

void topological_sort() {
    // zero_in_degree, idx : 0 ~ scc_list.size() - 1
    for(int idx = 0; idx < scc_list.size(); idx++) {
        if(in_degree[idx] == 0) {
            zero_in_degree.push(idx);
        }
    }

    // traversal
    while(!zero_in_degree.empty()) {
        int scc_cur = zero_in_degree.front();
        zero_in_degree.pop();
        topological_order.push_back(scc_cur);

        bool cur_winnable = (initial_in_degree[scc_cur] == 0); // 예외 조건
        for(int i = 0; !cur_winnable && i < scc_list[scc_cur].size(); i++) {
            int node = scc_list[scc_cur][i];
            int winnable_in_degree = 0;
            for(int before : adj_rev[node]) { // before->node 관계에 대해
                // node 가 다른 scc 에 속하고, 우승 가능한 before 정점의 수 계산
                if(scc_idx[before] != scc_idx[node] && winnable[scc_idx[before]]) {
                    winnable_in_degree++;
                }
            }
            if(winnable_in_degree < potential_winner.size()) { // 우승 가능 조건
                cur_winnable = true; // 만족 시 break
            }
        }
        if(cur_winnable) { // 우승 가능하면
            winnable[scc_cur] = true;
            for(int node : scc_list[scc_cur]) { // scc_cur 의 모든 정점을 추가
                potential_winner.push_back(node);
            }
        }

        for(int scc_next : scc_adj[scc_cur]) { // 위상 정렬, 다음 scc 로 이동
            in_degree[scc_next]--;
            if(in_degree[scc_next] == 0) {
                zero_in_degree.push(scc_next);
            }
        }
    }
}

void solve() {
    // Tarjan
    for(int i = 1; i <= N; i++) {
        if(!visited[i]) {
            dfs(i);
        }
    }

    // scc_idx
    for(int i = 0; i < scc_list.size(); i++) {
        for(int node : scc_list[i]) {
            scc_idx[node] = i;
        }
    }

    // scc_adj, in_degree
    for(int node = 1; node <= N; node++) {
        for(int next : adj[node]) {
            int from = scc_idx[node];
            int to = scc_idx[next];
            if(from != to) {
                scc_adj[from].push_back(to);
                initial_in_degree[to]++;
                in_degree[to]++;
            }
        }
    }
    topological_sort();

    // 우승 가능한 scc 중 위상 정렬 순서가 가장 늦은 scc 보다 먼저 방문한 scc 는 모두 우승 가능
    int latest_winnable_scc;
    for(int i = topological_order.size() - 1; i >= 0; i--) {
        if(winnable[topological_order[i]]) {
            latest_winnable_scc = i;
            break;
        }
    }    
    for(int i = latest_winnable_scc; i >= 0; i--) {
        int scc = topological_order[i];
        if(winnable[scc]) {
            continue;
        }
        winnable[scc] = true;
        for(int node : scc_list[scc]) {
            potential_winner.push_back(node);
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++) {
        int len, k;
        cin >> len;
        for(int j = 0; j < len; j++) {
            cin >> k;
            adj[i].push_back(k);
            adj_rev[k].push_back(i);
        }
    }
    solve();
    sort(potential_winner.begin(), potential_winner.end());
    cout << potential_winner.size() << ' ';
    for(int node : potential_winner) {
        cout << node << ' ';
    }
    return 0;
}