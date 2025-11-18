// https://www.acmicpc.net/problem/16978
// 수열과 쿼리 22
// 세그먼트 트리, 오프라인 쿼리

#include <iostream>
#include <vector>
#include <map>
using namespace std;
int N, M, query[100001][4];
long long arr[100001], segment_tree[400001];
vector<int> update, query_by_update[100001]; // query[cnt_update]
map<int,long long> result;

long long init_segment_tree(int start, int end, int node) {
    if(start == end) return segment_tree[node] = arr[start];
    int mid = (start + end) / 2;
    return segment_tree[node] = init_segment_tree(start, mid, node * 2)
                              + init_segment_tree(mid + 1, end, node * 2 + 1);
}

long long sum_segment_tree(int start, int end, int node, int left, int right) {
    if(left > end || right < start) return 0;
    if(left <= start && end <= right) return segment_tree[node];
    int mid = (start + end) / 2;
    return sum_segment_tree(start, mid, node * 2, left, right)
         + sum_segment_tree(mid + 1, end, node * 2 + 1, left, right);
}

void update_segment_tree(int start, int end, int node, int index, long long diff) {
    if(index < start || end < index) return;
    segment_tree[node] += diff;
    if(start == end) return;
    int mid = (start + end) / 2;
    update_segment_tree(start, mid, node * 2, index, diff);
    update_segment_tree(mid + 1, end, node * 2 + 1, index, diff);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++)
        cin >> arr[i];
    init_segment_tree(1, N, 1);
    cin >> M;
    for(int i = 0; i < M; i++) {
        cin >> query[i][0] >> query[i][1] >> query[i][2];
        if(query[i][0] == 1) update.push_back(i);
        else if(query[i][0] == 2) {
            cin >> query[i][3];
            query_by_update[query[i][1]].push_back(i);
        }
    }
    for(int cnt_update = 0; cnt_update <= update.size(); cnt_update++) {
        if(cnt_update > 0) {
            int idx = query[update[cnt_update - 1]][1];
            int value = query[update[cnt_update - 1]][2];
            update_segment_tree(1, N, 1, idx, value - arr[idx]);
            arr[idx] = value;
        }
        for(int i : query_by_update[cnt_update])
            result[i] = sum_segment_tree(1, N, 1, query[i][2], query[i][3]);
    }
    for(pair<const int,long long> &p : result)
        cout << p.second << '\n';
    return 0;
}