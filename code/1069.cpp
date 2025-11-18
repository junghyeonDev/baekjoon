// https://www.acmicpc.net/problem/1069
// 집으로
// 많은 조건 분기
// 걸어가기(걷기만) vs 한 번 점프하고 걷기 vs 두 번 점프하기(점프만)

#include <iostream>
#include <algorithm>
#include <cmath>
using namespace std;
int X, Y, D, T;
double dist, time_spent;

int main() {
    scanf("%d %d %d %d", &X, &Y, &D, &T);
    dist = sqrt(X * X + Y * Y);
    time_spent = dist; // 전부 걸어가는 경우
    time_spent = min(time_spent, ((int)dist / D * (T - D) + dist)); // 몫만큼 점프 후 걸어가는 경우
    time_spent = min(time_spent, ((int)dist / D + 1) * (T + D) - dist); // 몫보다 한번 더 점프 후 걸어가는 경우
    time_spent = min(time_spent, (double)((int)dist / D + ((int)dist / D == 0 ? 2 : 1)) * T); // 전부 점프만 하는 경우, (몫이 0 이면 몫보다 점프 두 번, 아니면 한 번 더)
    printf("%.9f", time_spent);
    return 0;
}