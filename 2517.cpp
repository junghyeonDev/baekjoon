// https://www.acmicpc.net/problem/2517
// 달리기
// 세그먼트 트리, 값/좌표 압축
// 각 선수의 능력치 <= 1b, 중복x => 값/좌표 압축
// 압축된 값에 대해 세그먼트 트리에 각 속도를 가진 선수의 추가 여부를 0/1 로 저장
// 느린 속도의 선수부터 차례대로 트리에 넣으며 자신의 앞 번호 중 본인보다 느린 선수의 수 계산

#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;
int N, original_speed[500001], result[500001];
vector<pair<int,int>> speed; // <speed,index>
int segment_tree[500001 * 4];

void compress_speed() {
    speed.assign(N + 1, {});
    for(int i = 1; i <= N; i++) {
        speed[i] = {original_speed[i], i};
    }
    sort(speed.begin(), speed.end());
    for(int i = 1; i <= N; i++) {
        speed[i].first = i; // original_speed -> 1 ~ N 으로 압축
    }
}

int init_segment_tree(int start, int end, int node) {
    if(start == end) {
        return segment_tree[node] = 0;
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

void update_segment_tree(int start, int end, int node, int index, int diff) {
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

void solve() {
    compress_speed(); // 1 ~ N 으로 속도 압축
    init_segment_tree(1, N, 1); // 압축된 속도를 노드 번호로 가지는 세그먼트 트리
    for(int i = 1; i <= N; i++) {
        result[speed[i].second] = speed[i].second - sum_segment_tree(1, N, 1, 1, speed[i].second);
        update_segment_tree(1, N, 1, speed[i].second, 1); // diff 1 고정
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++) {
        cin >> original_speed[i];
    }
    solve();    
    for(int i = 1; i <= N; i++) {
        cout << result[i] << '\n';
    }
    return 0;
}