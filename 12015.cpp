// https://www.acmicpc.net/problem/12015
// 가장 긴 증가하는 부분 수열 2
// 이분 탐색, LIS(최장 증가 부분 수열) 알고리즘, O(nlogn)

#include <iostream>
using namespace std;
int N, length;
int arr[1000001]; // arr[n](n >= 0) : 길이가 n+1인 부분 수열 중 마지막 수(수열 내 가장 큰 수)의 최소값

void binary_search(int key) {
    if(length == 0 || key > arr[length - 1]) {
        arr[length++] = key;
        return;
    }

    int start = 0;
    int end = length - 1;
    int mid;

    while(end - start >= 0) {
        mid = (start + end) / 2;
        if(key == arr[mid]) {
            return;
        } else if(key < arr[mid]) {
            end = mid - 1;
        } else {
            start = mid + 1;
        }
    }
    while(arr[mid] < key) { // arr[n]의 의미를 유지하기 위해 mid 값 조정
        mid++;
    }
    arr[mid] = key;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        int input;
        cin >> input;
        binary_search(input);
    }
    cout << length;    
    return 0;
}