// https://www.acmicpc.net/problem/2051
// 최소 버텍스 커버
// 이분 매칭, 쾨닉의 정리
// 참고
// https://en.wikipedia.org/wiki/K%C5%91nig%27s_theorem_(graph_theory)
// https://blog.naver.com/kks227/220967185015

#include <iostream>
#include <set>
#include <vector>
#include <memory.h>
#define set_A 0
#define set_B 1
using namespace std;
int N, M;
int visited[2][1001], match[2][1001];
int Z[2][1001]; // unmatched A or connected to unmatched A by alternating path
vector<int> adj[2][1001], mvc[2]; // mvc : min÷imum vertex cover

// dfs for bipartite matching
bool dfs_bipartite(int A) {
    visited[set_A][A] = 1;
    for(int B : adj[set_A][A]) {
        if(!match[set_B][B] || (!visited[set_A][match[set_B][B]] && dfs_bipartite(match[set_B][B]))) {
            match[set_B][B] = A;
            match[set_A][A] = B;
            return true;
        }
    }
    return false;
}

// dfs for alternating path
// idx : idx of set, set_A or set_B
// matched : 이전 경로의 match 여부
void dfs_alternating(int node, int idx, bool matched) {
    visited[idx][node] = 1;
    Z[idx][node] = 1; // unmatched A or connected to unmatched A by alternating path
    for(int next : adj[idx][node]) {
        if(visited[!idx][next] || (next == match[idx][node]) == matched) {
            continue;
        }
        dfs_alternating(next, !idx, !matched);
    }
}

void bipartite_matching() {
    memset(match, 0, sizeof(match));
    for(int A = 1; A <= N; A++) {
        memset(visited, 0, sizeof(visited));
        dfs_bipartite(A);
    }
    for(int A = 1; A <= N; A++) { // for each unmatched A
        if(!match[set_A][A]) { 
            memset(visited, 0, sizeof(visited));
            match[set_B][0] = 1;
            dfs_alternating(A, set_A, true); // alternating dfs
            match[set_B][0] = 0;
        }
    }
    for(int A = 1; A <= N; A++) { // in set_A && not in Z -> mvc
        if(!Z[set_A][A]) {
            mvc[set_A].push_back(A);
        }
    }
    for(int B = 1; B <= M; B++) { // in set_B && in Z -> mvc
        if(Z[set_B][B]) {
            mvc[set_B].push_back(B);
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int A = 1, len; A <= N; A++) {
        cin >> len;
        for(int i = 0, B; i < len; i++) {
            cin >> B;
            adj[set_A][A].push_back(B); // A -> B
            adj[set_B][B].push_back(A); // B -> A
        }
    }
    bipartite_matching();
    cout << mvc[set_A].size() + mvc[set_B].size() << '\n';
    cout << mvc[set_A].size();
    for(int A : mvc[set_A]) {
        cout << ' ' << A;
    }
    cout << '\n';
    cout << mvc[set_B].size();
    for(int B : mvc[set_B]) {
        cout << ' ' << B;
    }
    return 0;
}