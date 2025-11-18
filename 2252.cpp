// https://www.acmicpc.net/problem/2252
// 줄세우기
// 위상 정렬

#include <iostream>
#include <queue>
#include <vector>
using namespace std;
int N, M;
int in_degree[32001];
vector<int> adj[32001];
queue<int> zero_in_degree;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < M; i++) {
        int A, B; // A 가 B 의 앞에 서야 한다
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
        int cur = zero_in_degree.front();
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