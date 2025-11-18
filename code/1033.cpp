// https://www.acmicpc.net/problem/1033
// 칵테일
// 수학, 그래프, 유클리드 호제법

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
long N, lcm = 1, gcd, result[10], visited[10];
vector<pair<long,pair<long,long>>> adj[10];

long GCD(long a, long b) {
    if(a < b) {
        swap(a, b);
    }
    while(b != 0) {
        long t = a % b;
        a = b;
        b = t;
    }
    return a;
}

void dfs(long cur) {
    for(auto i : adj[cur]) {
        long next = i.first;
        long p = i.second.first;
        long q = i.second.second;
        if(!visited[next]) {
            result[next] = result[cur] * q / p;
            visited[next] = 1;
            dfs(next);
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N - 1; i++) {
        long a, b, p, q;
        cin >> a >> b >> p >> q;
        adj[a].push_back({b,{p, q}});
        adj[b].push_back({a,{q, p}});
        lcm *= (p * q / GCD(p, q));
    }
    result[0] = gcd = lcm;
    visited[0] = 1;
    dfs(0);
    for(int i = 0; i < N; i++) {
        gcd = GCD(gcd, result[i]);
    }
    for(int i = 0; i < N; i++) {
        cout << result[i] / gcd << ' ';
    }
    return 0;
}