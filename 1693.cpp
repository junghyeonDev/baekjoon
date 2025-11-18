// https://www.acmicpc.net/problem/1693
// 트리 색칠하기
// 트리 dp
// 예시를 몇 개 그려보면 N 개의 색을 모두 쓰지 않아도 최솟값을 만들 수 있음을 알 수 있음
// N <= 100,000 이므로 사용할 색의 수의 최댓값을 줄여야함
// h(N) 을 N 개의 색을 사용해야 최솟값을 구성할 수 있는 트리의 최소 노드 수라 할 때,
// h(N) 에서 N 번 색을 사용하는 노드의 인접 노드에서 1 ~ N-1 의 색을 최소 한 번 사용해야함
// 따라서 h(N) >= sum(h(k) from k = 1 to N-1) + 1 이므로 h(N) >= 2^(N-1)
// 공간복잡도 : O(NlogN), 시간복잡도 : O(N^2logN)

#include <iostream>
#include <cmath>
#include <vector>
#define INF 1e9
using namespace std;
int N, root = 1, C, dp[20][100001];
vector<int> adj[100001];

int get_dp(int color, int node, int parent) {
    int &ret = dp[color][node];
    if(ret > 0) {
        return ret;
    }
    ret = color;
    for(int child : adj[node]) {
        if(child == parent) {
            continue;
        }
        int cur = INF;
        for(int c = 1; c <= C; c++) {
            if(c == color) {
                continue;
            }
            cur = min(cur, get_dp(c, child, node));
        }
        ret += cur;
    }
    return ret;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    C = (int)log2(N) + 1;
    for(int i = 0, A, B; i < N - 1; i++) {
        cin >> A >> B;
        adj[A].push_back(B);
        adj[B].push_back(A);
    }
    int result = INF;
    for(int c = 1; c <= C; c++) {
        result = min(result, get_dp(c, root, root));
    }
    cout << result;
    return 0;
}