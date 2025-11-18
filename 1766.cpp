// https://www.acmicpc.net/problem/1766
// 문제집
// 위상 정렬
// 위상 정렬(Topological sort)
//  - 방향 그래프에 존재하는 각 정점들의 선행 순서를 위배하지 않으면서 모든 정점을 나열하는 것
//  - 하나의 방향 그래프에는 여러 위상 정렬이 존재할 수 있다
//  - 위상 정렬 과정에서 남은 정점 중 진입 차수가 0인 정점이 없으면 정렬은 중단된다
// 위 문제에서는 모든 문제를 풀 수 있는 경우만 입력으로 주어진다
// 가능하면 쉬운 문제부터 풀어야 한다는 조건에 의해 답은 하나만 존재한다

#include <iostream>
#include <queue>
#include <vector>
#include <algorithm>
using namespace std;
int N, M;
int in_degree[32001];
vector<int> adj[32001];
priority_queue<int, vector<int>, greater<int>> zero_in_degree;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < M; i++) {
        int A, B;
        cin >> A >> B;
        adj[A].push_back(B);
        in_degree[B]++;
    }
    for(int i = 1; i <= N; i++) {
        if(in_degree[i] == 0) {
            zero_in_degree.push(i);
        }
    }
    while(!zero_in_degree.empty()) {
        int cur = zero_in_degree.top();
        zero_in_degree.pop();
        printf("%d ", cur);
        for(int next : adj[cur]) {
            in_degree[next]--;
            if(in_degree[next] == 0) {
                zero_in_degree.push(next);
            }
        }
    }
    return 0;
}