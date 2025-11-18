// https://www.acmicpc.net/problem/1577
// 도로의 개수
// dp
// i,j 에 대해 dp(i-1,j) + dp(i,j-1)

#include <iostream>
#include <algorithm>
#include <vector>
#include <memory.h>
using namespace std;
int N, M, K;
int dx[2] = {-1, 0}, dy[2] = {0, -1};
vector<pair<pair<int,int>,pair<int,int>>> unavailable;
long long dp[101][101];

long long get_dp(int x, int y) {
    long long &ret = dp[x][y];
    if(ret != -1) return ret;
    if(x == 0 && y == 0) return ret = 1;
    ret = 0;
    for(int d = 0; d < 2; d++) {
        int nx = x + dx[d], ny = y + dy[d];
        if(nx < 0 || ny < 0) continue;
        pair<pair<int,int>,pair<int,int>> p = {{nx, ny}, {x, y}};
        if(!binary_search(unavailable.begin(), unavailable.end(), p)) {
            ret += get_dp(nx, ny);
        }
    }
    return ret;    
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    memset(dp, -1, sizeof(dp));
    cin >> N >> M >> K;
    for(int i = 0; i < K; i++) {
        pair<int,int> p1, p2;
        cin >> p1.first >> p1.second >> p2.first >> p2.second;
        unavailable.push_back(minmax(p1, p2));    
    }
    sort(unavailable.begin(), unavailable.end());
    cout << get_dp(N, M);
    return 0;
}