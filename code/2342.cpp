// https://www.acmicpc.net/problem/2342
// Dance Dance Revolution
// dp

#include <iostream>
#include <vector>
#include <algorithm>
#define INF 100000000
using namespace std;
vector<int> v;
int result = INF, dp[100001][5][5];

int get_cost(int from, int to) {
    if(from == 0) return 2;
    if(from == to) return 1;
    if(from - to == -2 || from - to == 2) return 4;
    return 3;
}

void fill_dp() {
    for(int i = 0; i < 100000; i++) {
        for(int j = 0; j < 5; j++) {
            for(int k = 0; k < 5; k++) {
                dp[i][j][k] = INF;
            }
        }
    }
    dp[0][v[0]][0] = 2;
    dp[0][0][v[0]] = 2;
    for(int i = 1; i < v.size(); i++) {
        int move = v[i];
        for(int left = 0; left < 5; left++) {
            for(int right = 0; right < 5; right++) {
                if(dp[i - 1][left][right] == INF) {
                    continue;
                }
                dp[i][move][right] = min(dp[i][move][right], dp[i - 1][left][right] + get_cost(left, move));
                dp[i][left][move] = min(dp[i][left][move], dp[i - 1][left][right] + get_cost(right, move));
            }
        }
    }
    for(int left = 0; left < 5; left++) {
        for(int right = 0; right < 5; right++) {
            result = min(result, dp[v.size() - 1][left][right]);
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    int move;
    while(true) {
        cin >> move;
        if(move == 0) {
            break;
        }
        v.push_back(move);
    }
    fill_dp();
    cout << result;
    return 0;
}