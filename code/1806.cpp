// https://www.acmicpc.net/problem/1806
// 부분합
// 투 포인터

#include <iostream>
#define MIN(x,y) ((x) < (y) ? (x) : (y))
#define INF 1000000
using namespace std;
int N, S, result = INF;
int arr[100000];

void algorithm() {
    int start = 0, end = 0, sum = 0;
    while(start <= end) {
        if(sum >= S) {
            result = MIN(result, end - start);
            sum -= arr[start++];
        } else if(end == N) {
            break;
        } else {
            sum += arr[end++];
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> S;
    for(int i = 0; i < N; i++) {
        cin >> arr[i];
    }
    algorithm();
    cout << (result == INF ? 0 : result);
    return 0;
}