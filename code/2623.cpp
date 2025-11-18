// https://www.acmicpc.net/problem/2623
// 음악프로그램
// 위상 정렬
// 가능한 답 중 아무거나 출력, 사이클이 존재하여 정렬 불가능한 경우 예외 처리

#include <iostream>
#include <vector>
#include <queue>
using namespace std;
int N, M, visited, in_degree[1001];
vector<int> topological_order, adj[1001];
priority_queue<int> zero_in_degree;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < M; i++) {
        int len, from, to;
        cin >> len >> from;
        for(int j = 1; j < len; j++) {
            cin >> to;
            adj[from].push_back(to);
            in_degree[to]++;
            from = to;
        }
    }
    for(int i = 1; i <= N; i++) {
        if(in_degree[i] == 0) {
            zero_in_degree.push(i);
        }
    }
    while(!zero_in_degree.empty()) {
        int cur = zero_in_degree.top();
        visited++;
        zero_in_degree.pop();
        topological_order.push_back(cur);
        for(int next : adj[cur]) {
            in_degree[next]--;
            if(in_degree[next] == 0) {
                zero_in_degree.push(next);
            }
        }
    }
    if(visited != N) { // cycle 이 존재하여 zero_in_degree 에 추가되지 못한 노드가 존재
        cout << 0;
        return 0;
    }
    for(int n : topological_order) {
        cout << n << '\n';
    }
    return 0;
}