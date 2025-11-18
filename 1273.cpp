// https://www.acmicpc.net/problem/1273
// 샷
// 세그먼트 트리, 누적 합
/* imos법
 * 아래 코드에서 누적 합을 이용하여 lazy segment tree 의 update_range 를 구현하는 아이디어
 * height 배열에 각 row 의 높이를 저장, 이후 누적 합을 구하는 과정에서
 * height[row]+1 ~ height[row]+cnt 까지 +point[color] 가 각각 더해짐
 * height[row]+cnt+1 에서 -point[color] 에 의해 상쇄되어 더 이상 더해지지 않음
 * 각 color, row 에 대해 독립적으로 적용됨
 * 참고 : https://driip.me/65d9b58c-bf02-44bf-8fba-54d394ed21e0
 */
// 이후 M 번의 query 에 대해 k 번째 높이를 찾아서 sum_point 출력
// 2243번, 12899번의 세그먼트 트리 + 이분 탐색과 동일

#include <iostream>
#define MAX_N 300'000
#define MAX_H 3'000'000
using namespace std;
int N, M;
int point[3] = {1,2,5}, height[MAX_N + 1];
int sum_point[MAX_H + 1]; // 높이에 따른 점수의 합, 최대 높이 : 3 * 1'000'000
int segment_tree[4 * MAX_H + 1]; // 높이 1 ~ 3'000'000 에 대해 존재 여부를 0/1 로 저장

int init_segment_tree(int start, int end, int node) {
    if(start == end) {
        return segment_tree[node] = (sum_point[start] ? 1 : 0);
    }
    int mid = (start + end) / 2;
    return segment_tree[node] = init_segment_tree(start, mid, node * 2)
                              + init_segment_tree(mid + 1, end, node * 2 + 1);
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

// 존재하는 k 번째 높이 반환
int find_height(int start, int end, int node, int k) {
    if(k <= 0 || k > segment_tree[node]) {
        return 0;
    }
    if(start == end) { // segment_tree[node] == 1 && k == 1
        return end;
    }
    int mid = (start + end) / 2;
    if(k <= segment_tree[node * 2]) {
        return find_height(start, mid, node * 2, k);
    } else  {
        return find_height(mid + 1, end, node * 2 + 1, k - segment_tree[node * 2]);
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int color = 0; color < 3; color++) {
        for(int row = 1, cnt; row <= N; row++) {
            cin >> cnt;
            sum_point[height[row] + 1] += point[color];
            sum_point[height[row] + cnt + 1] -= point[color];
            height[row] += cnt;
        }
    }
    for(int h = 1; h <= MAX_H; h++) {
        sum_point[h] += sum_point[h - 1];
    }
    init_segment_tree(1, MAX_H, 1);
    cin >> M;
    for(int i = 0, k; i < M; i++) {
        cin >> k;
        int h = find_height(1, MAX_H, 1, k); // 존재하는 높이 중 k 번째 높이
        cout << sum_point[h] << '\n';
        update_segment_tree(1, MAX_H, 1, h, -1); // 높이 h 제거
    }
    return 0;
}