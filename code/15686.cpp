// https://www.acmicpc.net/problem/15686
// 치킨 배달
// 백트래킹, 브루트포스

#include <iostream>
#define INF 100000000
#define MIN(x,y) ((x) < (y) ? (x) : (y))
#define ABS(n) ((n) > 0 ? (n) : ((-1) * (n)))
using namespace std;
int N, M, result = INF;
int map[51][51];
int num_house;
int house[101][2];
int num_chicken;
int chicken[14][2];
bool chicken_selected[14];

void calculate_distance() {
    int distance = 0;
    for(int h = 1; h <= num_house; h++) {
        int least = INF;
        for(int c = 1; c <= num_chicken; c++) {
            if(chicken_selected[c]) {
                least = MIN(least, ABS(house[h][0] - chicken[c][0]) + ABS(house[h][1] - chicken[c][1]));
            }
        }
        distance += least;
    }
    result = MIN(result, distance);
}

void backtracking(int cnt, int idx) {
    if(cnt == M) {
        calculate_distance();
        return;
    }
    for(int i = idx; i <= num_chicken; i++) {
        if(!chicken_selected[i]) {
            chicken_selected[i] = true;
            backtracking(cnt + 1, i + 1);
            chicken_selected[i] = false;
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= N; j++) {
            cin >> map[i][j];
            if(map[i][j] == 1) {
                num_house++;
                house[num_house][0] = i;
                house[num_house][1] = j;
            } else if(map[i][j] == 2) {
                num_chicken++;
                chicken[num_chicken][0] = i;
                chicken[num_chicken][1] = j;
            }
        }
    }

    backtracking(0, 1);
    cout << result;
    return 0;
}