// https://www.acmicpc.net/problem/14003
// 가장 긴 증가하는 부분 수열 5
// LIS(최장 증가 부분 수열) 알고리즘, O(nlogn) - 이분탐색
// 12015에서 track 배열을 추가하여 LIS의 길이 뿐 아니라 LIS 배열까지 출력

#include <iostream>
using namespace std;
int N, length;
int input[1000001]; // 입력값
int arr[1000001]; // arr[n](n >= 0) : 길이가 n+1인 부분 수열 중 마지막 수(수열 내 가장 큰 수)의 최소값
int track[1000001]; // track[n](n >= 0) : input[n]이 부분 수열에 포함된 경우 해당 배열에서의 index(>= 0), 이분 탐색에 의해 찾아진 arr 의 mid 값

void binary_search(int key, int input_index) {
    if(length == 0 || key > arr[length - 1]) {
        arr[length] = key;
        track[input_index] = length;
        length++;
        return;
    }

    int start = 0;
    int end = length - 1;
    int mid;

    while(end - start >= 0) {
        mid = (start + end) / 2;
        if(key == arr[mid]) {
            track[input_index] = mid;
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
    track[input_index] = mid;
}

void print_LIS() {
    int temp_length = length - 1;
    int* arr_LIS = new int[length];
    for(int i = N - 1; i >= 0 && temp_length >= 0; i--) {
        if(track[i] == temp_length) {
            arr_LIS[temp_length] = input[i];
            temp_length--;
        }
    }
    for(int i = 0; i < length - 1; i++) {
        cout << arr_LIS[i] << ' ';
    }
    cout << arr_LIS[length - 1];
    delete[] arr_LIS;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> input[i];
        binary_search(input[i], i);
    }
    cout << length << '\n';
    print_LIS();
    return 0;
}