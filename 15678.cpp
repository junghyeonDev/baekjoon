// https://www.acmicpc.net/problem/15678
// 연세워터파크
// dp
// dp[k] : arr[k] 에 도착 시 만들 수 있는 최대 점수
// dp[i] 일 때 i-D ~ i-1 사이의 구간에서 dp 의 최댓값이 필요하므로
// arr 이 아닌 dp 로 max 세그먼트 트리 구성 후 dp 진행과 함께 update

#include <iostream>
#include <algorithm>
#define INF 1'000'000'007
using namespace std;
int N, D;
long long res, arr[100001], dp[100001], segment_tree[400001];

long long init_segment_tree(int start, int end, int node) {
    if(start == end) {
        return segment_tree[node] = dp[start];
    }
    int mid = (start + end) / 2;
    return segment_tree[node] = max(init_segment_tree(start, mid, node * 2),
                                    init_segment_tree(mid + 1, end, node * 2 + 1));
}

long long get_max_value(int start, int end, int node, int left, int right) {
    if(left > end || right < start) {
        return -INF;
    }
    if(left <= start && end <= right) {
        return segment_tree[node];
    }
    int mid = (start + end) / 2;
    return max(get_max_value(start, mid, node * 2, left, right),
               get_max_value(mid + 1, end, node * 2 + 1, left, right));
}

long long update_segment_tree(int start, int end, int node, int index) {
    if(index < start || end < index) {
        return segment_tree[node];
    }
    if(start == end) {
        return segment_tree[node] = dp[index];
    }
    int mid = (start + end) / 2;
    return segment_tree[node] = max(update_segment_tree(start, mid, node * 2, index),
                                    update_segment_tree(mid + 1, end, node * 2 + 1, index));    
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> D;
    for(int i = 1; i <= N; i++) {
        cin >> arr[i];
    }
    res = dp[1] = arr[1];
    init_segment_tree(1, N, 1);
    for(int i = 2; i <= N; i++) {
        dp[i] = arr[i] + max(0LL, get_max_value(1, N, 1, max(1, i - D), i - 1));
        res = max(res, dp[i]);
        update_segment_tree(1, N, 1, i);
    }
    cout << res;
    return 0;
}