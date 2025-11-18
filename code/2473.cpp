// https://www.acmicpc.net/problem/2467
// 세 용액
// 정렬, 투 포인터

// 두 용액에서 세 용액을 선택하는 것으로 변경
// 최대 1b * 3 이므로 sum 을 long 으로 변경
// 각 N 에 대하여 하나를 고정적으로 선택(fixed)한 후 나머지에 대해 투 포인터 진행

#include <iostream>
#include <algorithm>
#define ABS(x) ((x) > 0 ? (x) : (-1)*(x))
#define INF 1000000001
using namespace std;
int N;
int arr[100000];
long result[3] = {INF, INF, INF};

void algorithm() {
    for(int fixed = 0; fixed < N; fixed++) {
        int start = 0, end = N - 1;
        long sum;
        while(start < end) {
            sum = (long)arr[fixed] + arr[start] + arr[end];
            if(start != fixed && end != fixed && ABS(sum) < ABS(result[0] + result[1] + result[2])) {
                result[0] = arr[start];
                result[1] = arr[end];
                result[2] = arr[fixed];
            }
            if(sum < 0) {
                start++;
            } else {
                end--;
            }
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
    sort(result, result + 3);
    cout << result[0] << ' ' << result[1] << ' ' << result[2];
    return 0;
}