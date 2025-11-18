// https://www.acmicpc.net/problem/5541
// 釘 (Nails)
// 누적 합(imos법), 스위핑
// 특수한 형태(이차원)에서의 imos법
// M 번의 쿼리에 대해 6개의 값으로 표현 이후 3번의 스위핑
// 16572번(dp)처럼 O(N^2)으로도 풀이 가능

#include <iostream>
using namespace std;
int N, M, map[5000 + 3][5000 + 3], cnt = 0;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0, A, B, X; i < M; i++) {
        cin >> A >> B >> X; // (A,B), (A+X,B), (A+X,B+X) 를 꼭짓점으로 하는 삼각형
        map[A][B]++; map[A][B + 1]--;
        map[A + X + 1][B]--; map[A + X + 1][B + X + 2]++;
        map[A + X + 2][B + 1]++; map[A + X + 2][B + X + 2]--;
    }
    // +y 방향 스위핑
    for(int j = 1; j <= N; j++) {
        for(int i = 1; i <= N; i++) {
            map[i][j] += map[i - 1][j];
        }
    }
    // +x 방향 스위핑
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= N; j++) {
            map[i][j] += map[i][j - 1];
        }
    }
    // +xy 방향(대각선) 스위핑
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= N; j++) {
            map[i][j] += map[i - 1][j - 1];
        }
    }
    // count
    for(int i = 1; i <= N; i++) {
        for(int j = 1; j <= N; j++) {
            if(map[i][j]) {
                cnt++;
            }
        }
    }
    cout << cnt;
    return 0;
}