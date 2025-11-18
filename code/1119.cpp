// https://www.acmicpc.net/problem/1119
// 그래프
// 그래프 이론, 그래프 탐색, 연결 요소(connected component)
// vertex 개의 노드를 연결하기 위해 필요한 최소의 edge = vertex - 1 (트리 개념)
// 각 connected component 에 대해 vertex - 1 을 초과한 수의 edge 의 합과
// connected component 의 수의 관계에 따라 결과 출력
// 예외처리
//  - connected component 의 수가 1 이면 연결 불필요
//  - vertex < 2 이면 연결 불가(-1)

#include <iostream>
#include <vector>
using namespace std;
int N, adj[50][50], visited[50], result;
vector<pair<int,int>> connected_component; // vertex, surplus edge

pair<int,int> dfs(int node) {
    visited[node] = 1;
    int vertex = 1, edge = 0;
    for(int i = 0; i < N; i++) {
        if(!adj[node][i]) {
            continue;
        }
        edge++;
        if(visited[i]) {
            continue;
        }
        pair<int,int> p = dfs(i);
        vertex += p.first;
        edge += p.second;
    }
    return {vertex, edge};
}

void solve() {
    for(int i = 0; i < N; i++) {
        if(!visited[i]) {
            pair<int,int> p = dfs(i);
            connected_component.push_back({p.first, p.second / 2 - (p.first - 1)});
        }
    }

    if(connected_component.size() == 1) {
        result = 0;
        return;
    }

    int surplus = 0;
    for(pair<int,int> &p : connected_component) {
        if(p.first < 2) {
            result = -1;
            return;
        }
        surplus += p.second;
    }
    result = (connected_component.size() <= surplus + 1 ? connected_component.size() - 1 : -1);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        for(int j = 0; j < N; j++) {
            char c;
            cin >> c;
            adj[i][j] = (c == 'Y');
        }
    }
    solve();
    cout << result;
    return 0;
}