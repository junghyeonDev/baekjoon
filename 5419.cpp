// https://www.acmicpc.net/problem/5419
// 북서풍
// 세그먼트 트리, 스위핑, 값/좌표 압축
// 서 -> 동 순서대로 idx 부여(cmp_horizontal), 값/좌표 압축과 동일한 효과
// 북 -> 남 순서대로 재정렬 후 idx 가 증가하는 순서쌍의 수를 계산(cmp_vertical)
//  - 각 idx 값의 포함 여부를 0/1 로 하는 세그먼트 생성(init_segment_tree)
//  - 북 -> 남 순서대로 자신이 가진 idx 보다 작으면서 먼저 추가된 수 계산(sum_segment_tree)
//  - 자신의 idx 를 세그먼트 트리에 추가(update_segment_tree)

#include <iostream>
#include <algorithm>
#include <memory.h>
using namespace std;

struct Point {
    int x, y, idx;
};

int T, N;
long long segment_tree[75001 * 4];
Point p[75001];

bool cmp_horizontal(const Point &p1, const Point &p2) { // (x 작은 순, y 큰 순) 정렬
    return (p1.x != p2.x ? p1.x < p2.x : p1.y > p2.y);
}

bool cmp_vertical(const Point &p1, const Point &p2) { // (y 큰순, x 작은 순) 정렬
    return (p1.y != p2.y ? p1.y > p2.y : p1.x < p2.x);
}

long long init_segment_tree(int start, int end, int node) {
    if(start == end) {
        return segment_tree[node] = 0;
    }
    int mid = (start + end) / 2;
    return segment_tree[node] = init_segment_tree(start, mid, node * 2)
                              + init_segment_tree(mid + 1, end, node * 2 + 1);
}

long long sum_segment_tree(int start, int end, int node, int left, int right) {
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

void update_segment_tree(int start, int end, int node, int index, long long diff) {
    if(index < start || index > end) {
        return;
    }
    segment_tree[node] += diff;
    if(start == end) {
        return;
    }
    int mid = (start + end) / 2;
    update_segment_tree(start, mid, node * 2, index, diff);
    update_segment_tree(mid + 1, end, node * 2 + 1, index, diff);
}

long long solve() {
    long long result = 0;
    // horizontal 순서대로 idx 부여
    sort(p + 1, p + N + 1, cmp_horizontal);
    for(int i = 1; i <= N; i++) {
        p[i].idx = i;
    }
    // vertical 순서대로 재정렬 시 그대로 순서가 유지되는 순서쌍 계산
    sort(p + 1, p + N + 1, cmp_vertical);
    for(int i = 1; i <= N; i++) {
        result += sum_segment_tree(1, N, 1, 1, p[i].idx);
        update_segment_tree(1, N, 1, p[i].idx, 1);
    }
    return result;
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> T;
    for(int t = 0; t < T; t++) {
        memset(segment_tree, 0, sizeof(segment_tree));
        cin >> N;
        for(int i = 1; i <= N; i++) { // idx : [1,N]
            cin >> p[i].x >> p[i].y;
        }
        cout << solve() << '\n';
    }
    return 0;
}