// https://www.acmicpc.net/problem/12849
// 본대 산책
// 그래프 이론 + dp

#include <iostream>
#include <vector>
#define MOD 1000000007
using namespace std;
int D, dp[8][100000];
vector<int> adj[8];

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    vector<pair<int,int>> adj_info = {{0,1},{0,2},{1,2},{1,3},{2,3},{2,4},{3,4},{3,5},{4,5},{4,6},{5,7},{6,7}};
    for(pair<int,int> p : adj_info) {
        adj[p.first].push_back(p.second);
        adj[p.second].push_back(p.first);
    }
    cin >> D;

    dp[0][0] = 1;
    for(int d = 1; d <= D; d++) {
        for(int cur = 0; cur < 8; cur++) {
            for(int next : adj[cur]) {
                dp[next][d] = (dp[next][d] + dp[cur][d - 1]) % MOD;
            }
        }
    }
    cout << dp[0][D];
    return 0;
}