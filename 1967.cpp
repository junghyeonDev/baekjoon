// https://www.acmicpc.net/problem/1967
// 트리의 지름
// 그래프 탐색
// 가중치 트리의 지름 : 한 정점에서 전체 순회 시 cost가 가장 큰 점은 지름의 양 끝점 중 하나이므로
// 해당 정점에서 순회하여 지름을 구할 수 있다.

#include <iostream>
#include <vector>
using namespace std;
int N;
vector<pair<int,int>> adj[10001];
int visited[10001][2]; // [0] : first traversal, [1] : second traversal
void dfs(int start, int type) {
    for(pair<int,int> p : adj[start]) {
        int end = p.first;
        int weight = p.second;
        if(!visited[end][type]) {
            visited[end][type] = visited[start][type] + weight;
            dfs(end, type);
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N - 1; i++) {
        int parent, child, weight;
        cin >> parent >> child >> weight;
        adj[parent].push_back({child, weight});
        adj[child].push_back({parent, weight});
    }
    
    visited[1][0] = 1;
    dfs(1, 0);
    int node_diameter;
    int max_visited = 0;
    for(int i = 1; i <= N; i++) {
        if(max_visited < visited[i][0]) {
            max_visited = visited[i][0];
            node_diameter = i;
        }
    }

    visited[node_diameter][1] = 1; // 처음에 1로 시작하였으므로(dfs시 역행 방지)
    dfs(node_diameter, 1);
    int diameter = 0;
    for(int i = 1; i <= N; i++) {
        if(diameter < visited[i][1]) {
            diameter = visited[i][1];
        }
    }
    cout << diameter - 1; // 출력 시 -1
    return 0;
}