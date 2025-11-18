// https://www.acmicpc.net/problem/1253
// 좋다
// 이분 탐색

// #include <iostream>
// #include <algorithm>
// using namespace std;

// int main() {
// 	cin.tie(NULL);
// 	cout.tie(NULL);
// 	ios_base::sync_with_stdio(false);

//     int N, arr[2000], cnt = 0;
//     cin >> N;
//     for(int i = 0; i < N; i++)
//         cin >> arr[i];
//     sort(arr, arr + N);
//     for(int i = 0; i < N; i++) for(int j = 0; j < N; j++) {
//         if(i == j) continue;
//         if(upper_bound(arr, arr + N, arr[i] - arr[j]) - lower_bound(arr, arr + N, arr[i] - arr[j]) > (arr[i] == arr[j] * 2) + (arr[j] == 0)) {
//             cnt++;
//             break;
//         }
//     }
//     cout << cnt;
//     return 0;
// }

#include <iostream>
#include <algorithm>
using namespace std;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    int N, arr[2000], cnt = 0;
    cin >> N;
    for(int i = 0; i < N; i++)
        cin >> arr[i];
    sort(arr, arr + N);
    for(int i = 0; i < N; i++) {
        int l = 0, r = N - 1;
        int cur = arr[i];
        while(l < r) {
            int sum = arr[l] + arr[r];
            if(sum < cur) l++;
            else if(sum > cur) r--;
            else if(l != i && r != i) {
                cnt++;
                break;
            } else {
                if(l == i) l++;
                if(r == i) r--;
            }
            
        }
    }
    cout << cnt;
    return 0;
}