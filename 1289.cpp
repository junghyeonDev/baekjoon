// https://www.acmicpc.net/problem/1289
// 트리의 가중치
// dp, 트리 dp
// 트리 dp 라고 말하기 약간 애매(...?)한 dfs 한 번으로 풀리는 문제
// (1) * A + (1 + A) * B + (1 + A + B) * C + (1 + A + B + C) * D 와 같은 형태로 정리 가능

#include <iostream>
#include <memory.h>
#include <vector>
#define MOD 1'000'000'007
using namespace std;

struct Edge {
    int to, weight;
};

int N, root = 1;
long long result = 0;
vector<Edge> adj[100001];

long long dfs(int node, int parent) {
    long long sum_factor = 1;
    for(auto [child, weight] : adj[node]) { // search C++ Structured Binding
        if(child == parent) {
            continue;
        }
        long long cur_factor = (dfs(child, node) * weight) % MOD;
        result = (result + sum_factor * cur_factor) % MOD;
        sum_factor = (sum_factor + cur_factor) % MOD;
    }
    return sum_factor;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N - 1; i++) {
        int A, B, weight;
        cin >> A >> B >> weight;
        adj[A].push_back({B, weight});
        adj[B].push_back({A, weight});
    }
    dfs(root, root);
    cout << result << '\n';
    return 0;
}