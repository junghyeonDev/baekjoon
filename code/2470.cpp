// https://www.acmicpc.net/problem/2470
// 두 용액
// 정렬, 투 포인터

#include <iostream>
#include <algorithm>
#define ABS(x) ((x) > 0 ? (x) : (-1)*(x))
#define INF 1000000000
using namespace std;
int N, result[2] = {INF, INF};
int arr[100000];

void algorithm() {
    int start = 0, end = N - 1, sum;
    while(start < end) {
        sum = arr[start] + arr[end];
        if(ABS(sum) < ABS(result[0] + result[1])) {
            result[0] = arr[start];
            result[1] = arr[end];
        }
        if(sum < 0) {
            start++;
        } else {
            end--;
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

	cin >> N;
	for(int i = 0; i < N; i++) {
		cin >> arr[i];
	}
    sort(arr, arr + N);
    algorithm();
    cout << result[0] << ' ' << result[1];
    return 0;
}