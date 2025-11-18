// https://www.acmicpc.net/problem/11725
// 트리의 부모 찾기
// 그래프, 트리 순회
// try1 : (입력이 이진트리인줄 착각)차수가 3임을 활용하여 이차원배열로 직접 구현
// try2 : 인접행렬

#include <iostream>
#include <vector>
using namespace std;
int N;
vector<int> adj[100001];
int visited[100001];
int parent[100001];

void dfs(int root) {
    for(int node : adj[root]) {
        if(!visited[node]) {
            visited[node] = 1;
            parent[node] = root;
            dfs(node);
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N - 1; i++) {
        int n1, n2;
        cin >> n1 >> n2;
        adj[n1].push_back(n2);
        adj[n2].push_back(n1);
    }
    visited[1] = 1;
    dfs(1);
    for(int i = 2; i <= N; i++) {
        cout << parent[i] << '\n';
    }
    return 0;
}