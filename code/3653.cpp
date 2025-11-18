// https://www.acmicpc.net/problem/3653
// 영화 수집
// 세그먼트 트리
// height 배열에 각 영화의 높이를 저장, 영화를 빼서 가장 위로 올리는 경우 높이를 N + idx(1~M) 로 저장
// 세그먼트 트리에 높이 별로 영화의 존재 여부를 0/1 로 저장하여
// 현재 보려는 영화보다 더 높은 높이에 존재하는 영화의 수를 출력

#include <iostream>
#include <memory.h>
using namespace std;
int T, N, M, height[200001], segment_tree[800001]; // 4 * (N + M) <= 800'000

int init_segment_tree(int start, int end, int node) {
    if(start == end) {
        return segment_tree[node] = (height[start] ? 1 : 0);
    }
    int mid = (start + end) / 2;
    return segment_tree[node] = init_segment_tree(start, mid, node * 2)
                              + init_segment_tree(mid + 1, end, node * 2 + 1);

}

int sum_segment_tree(int start, int end, int node, int left, int right) {
    if(left > end || right < start) {
        return 0;
    }
    if(left <= start && end <= right) {
        return segment_tree[node];
    }
    int mid = (start + end) / 2;
    return sum_segment_tree(start, mid, node * 2, left, right)
         + sum_segment_tree(mid + 1, end, node * 2 + 1, left, right);
}

int update_segment_tree(int start, int end, int node, int index, int diff) {
    if(index < start || end < index) {
        return segment_tree[node];
    }
    segment_tree[node] += diff;
    if(start == end) {
        return segment_tree[node];
    }
    int mid = (start + end) / 2;
    return segment_tree[node] = update_segment_tree(start, mid, node * 2, index, diff)
                              + update_segment_tree(mid + 1, end, node * 2 + 1, index, diff);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int t = 0; t < T; t++) {
        memset(height, 0, sizeof(height));
        memset(segment_tree, 0, sizeof(segment_tree));
        cin >> N >> M;
        for(int i = 1; i <= N; i++) {
            height[i] = N - i + 1;
        }
        init_segment_tree(1, N + M, 1);
        for(int i = 1, movie; i <= M; i++) {
            cin >> movie;
            update_segment_tree(1, N + M, 1, height[movie], -1);
            cout << sum_segment_tree(1, N + M, 1, height[movie], N + M) << ' ';
            update_segment_tree(1, N + M, 1, height[movie] = N + i, 1);
        }
        cout << '\n';
    }
    return 0;
}