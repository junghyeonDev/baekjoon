// https://www.acmicpc.net/problem/17472
// 다리 만들기 2
// 구현, 그래프 탐색, 최소 스패닝 트리

#include <iostream>
#include <algorithm>
#include <numeric>
#include <vector>
using namespace std;

struct Edge {
    int from, to, weight;
    bool operator<(const Edge &e) const {
        return weight < e.weight;
    }
};

int N, M, map[10][10], visited[10][10], cnt = 0;
int dx[4] = {-1,1,0,0}, dy[4] = {0,0,-1,1};
int parent[10], result = 0;
vector<Edge> edges;

void dfs(int x, int y, int n) {
    map[x][y] = n;
    visited[x][y] = 1;
    for(int i = 0; i < 4; i++) {
        int nx = x + dx[i], ny = y + dy[i];
        if(nx < 0 || nx >= N || ny < 0 || ny >= M || visited[nx][ny] || !map[nx][ny])
            continue;
        dfs(nx, ny, n);
    }
}

int find_parent(int node) {
    if(parent[node] == node) return node;
    return parent[node] = find_parent(parent[node]);
}

void union_parent(int node1, int node2) {
    node1 = find_parent(node1);
    node2 = find_parent(node2);
    if(node1 != node2) parent[node1] = node2;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < N; i++)
        for(int j = 0; j < M; j++)
            cin >> map[i][j];
    for(int i = 0; i < N; i++)
        for(int j = 0; j < M; j++)
            if(!visited[i][j] && map[i][j])
                dfs(i, j, ++cnt);
    for(int i = 0; i < N; i++) {
        int j1 = 0, j2;
        while(j1 < M && map[i][j1] == 0)
            j1++;
        j2 = j1 + 1;
        while(j1 < M && j2 < M) {
            while(j1 < M && map[i][j1] != 0)
                j1++;
            j2 = j1;
            while(j2 < M && map[i][j2] == 0)
                j2++;
            if(j1 != j2 && j1 - 1 >= 0 && j2 < M && j2 - j1 >= 2) {
                // printf("land %d, land %d 연결, 길이 %d\n", map[i][j1 - 1], map[i][j2], j2 - j1);
                edges.push_back({map[i][j1 - 1], map[i][j2], j2 - j1});
            }
            j1 = j2 + 1;
        }
    }
    for(int i = 0; i < M; i++) {
        int j1 = 0, j2;
        while(j1 < M && map[j1][i] == 0)
            j1++;
        j2 = j1 + 1;
        while(j1 < N && j2 < N) {
            while(j1 < N && map[j1][i] != 0)
                j1++;
            j2 = j1;
            while(j2 < N && map[j2][i] == 0)
                j2++;
            if(j1 != j2 && j1 - 1 >= 0 && j2 < N && j2 - j1 >= 2) {
                // printf("land %d, land %d 연결, 길이 %d\n", map[j1 - 1][i], map[j2][i], j2 - j1);
                edges.push_back({map[j1 - 1][i], map[j2][i], j2 - j1});
            }
            j1 = j2 + 1;
        }
    }
    sort(edges.begin(), edges.end());
    iota(parent, parent + 10, 0);
    for(Edge e : edges) {
        // printf("%d-%d, %d\n", e.to, e.from, e.weight);
        if(find_parent(e.from) != find_parent(e.to)) {
            result += e.weight;
            union_parent(e.from, e.to);
        }
    }
    int p = find_parent(1);
    for(int i = 2; i <= cnt; i++)
        if(find_parent(i) != p) {
            cout << -1;
            return 0;
        }
    cout << result;
    return 0;
}