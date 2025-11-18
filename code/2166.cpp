// https://www.acmicpc.net/problem/2166
// 다각형의 면적
// 신발끈 공식

#include <iostream>
#define ABS(x) ((x) > 0 ? (x) : (-1)*(x))
using namespace std;
int N;
long long int arr[10001][2];

double algorithm() {
    long long int result = 0;
    for(int x = 1; x <= N; x++) {
        int y = (x == N ? 1 : x + 1);
        result += arr[x][0] * arr[y][1];
        y = (x == 1 ? N : x - 1);
        result -= arr[x][0] * arr[y][1];
    }
    return (double)ABS(result) / 2;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++) {
        cin >> arr[i][0];
        cin >> arr[i][1];
    }
    printf("%.1f", algorithm());
    return 0;
}