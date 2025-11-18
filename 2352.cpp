// https://www.acmicpc.net/problem/2352
// 반도체 설계
// 이분 탐색, LIS(nlogn)

#include <iostream>
using namespace std;
int N, arr[40000], res[40000], len;

int binary_search(int l, int r, int value) {
    if(l >= r) return r;
    int mid = (l + r) / 2;
    if(res[mid] >= value) return binary_search(l, mid, value);
    else return binary_search(mid + 1, r, value);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++)
        cin >> arr[i];
    res[0] = arr[0];
    len = 1;
    for(int i = 1; i < N; i++) {
        if(arr[i] > res[len - 1]) {
            res[len++] = arr[i];
        } else {
            int idx = binary_search(0, len - 1, arr[i]);
            res[idx] = arr[i];
        }
    }
    cout << len;
    return 0;
}