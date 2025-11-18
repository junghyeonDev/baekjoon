// https://www.acmicpc.net/problem/1015
// 수열 정렬
// 정렬

#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
int N, P[51];
vector<pair<int,int>> arr; // {index, value}

bool compare(const pair<int,int>& p1, const pair<int,int>& p2) {
    // 값이 작은 것이 앞, 같으면 index 작은 것이 앞
    if(p1.second == p2.second) {
        return p1.first < p2.first;
    }
    return p1.second < p2.second;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        int n;
        cin >> n;
        arr.push_back({i, n});
    }
    sort(arr.begin(), arr.end(), compare);
    for(int i = 0; i < N; i++) {
        int P_inverse = arr[i].first;
        P[P_inverse] = i;
    }
    for(int i = 0; i < N; i++) {
        printf("%d ", P[i]);
    }
    return 0;
}