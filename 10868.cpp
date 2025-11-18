// https://www.acmicpc.net/problem/10868
// 최솟값
// 세그먼트 트리, 희소 배열

#include <iostream>
#include <algorithm>
#define INF 1e9
using namespace std;
int N, M;
int arr[100001];
int segment_tree[400001];

int init_segment_tree(int start, int end, int node) {
    if(start == end) {
        return segment_tree[node] = arr[start];
    }
    int mid = (start + end) / 2;
    return segment_tree[node] = min(init_segment_tree(start, mid, node * 2),
                                    init_segment_tree(mid + 1, end, node * 2 + 1));
}

int min_segment_tree(int start, int end, int node, int left, int right) {
    if(left > end || right < start) {
        return INF;
    }
    if(left <= start && end <= right) {
        return segment_tree[node];
    }
    int mid = (start + end) / 2;
    return min(min_segment_tree(start, mid, node * 2, left, right),
               min_segment_tree(mid + 1, end, node * 2 + 1, left, right));
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 1; i <= N; i++) {
        cin >> arr[i];
    }
    init_segment_tree(1, N, 1);
    for(int i = 0; i < M; i++) {
        int A, B;
        cin >> A >> B;
        cout << min_segment_tree(1, N, 1, A, B) << '\n';
    }
    return 0;
}