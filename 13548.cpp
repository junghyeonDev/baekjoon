// https://www.acmicpc.net/problem/13548
// 수열과 쿼리 6
// 오프라인 쿼리, mo's
// cnt_table 에 arr 에서 개수가 cnt 인 요소의 개수를 저장하여 cnt 의 최댓값를 관리
// 즉, cnt 배열에 대한 cnt 배열

#include <iostream>
#include <algorithm>
#include <cmath>
#include <vector>
using namespace std;

struct query {
    int idx, left, right;
};

int N, M, sq, arr[100001], max_cnt;
int cnt[100001]; // cnt[arr[i]] : arr 에서 arr[i] 의 개수
int cnt_table[100001]; // cnt_table[i] : cnt 에서 i 의 개수
int res[100001]; // res[query idx] : 문제에서 요구하는 결과
vector<query> queries;

bool cmp_sqrt(const query &q1, const query &q2) {
    if(q1.left / sq != q2.left / sq)
        return q1.left / sq < q2.left / sq;
    return q1.right < q2.right;
}

void add_count(int num) {
	if(cnt[num] != 0) cnt_table[cnt[num]]--;
	cnt[num]++;
	cnt_table[cnt[num]]++;
	max_cnt = max(max_cnt, cnt[num]);
}

void remove_count(int num) {
	cnt_table[cnt[num]]--;
	if(max_cnt == cnt[num] && cnt_table[cnt[num]] == 0)
		max_cnt--;
	cnt[num]--;
	cnt_table[cnt[num]]++;
}

void mos() {
    sq = sqrt(N);
    sort(queries.begin(), queries.end(), cmp_sqrt);
	int l = 0, r = 0;
    for(int i = 0; i < M; i++) {
		int nl = queries[i].left, nr = queries[i].right;
		while(l < nl) remove_count(arr[l++]);
		while(l > nl) add_count(arr[--l]);
		while(r < nr) add_count(arr[++r]);
		while(r > nr) remove_count(arr[r--]);
        res[queries[i].idx] = max_cnt;
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 1; i <= N; i++)
        cin >> arr[i];
    cin >> M;
    for(int i = 1, l, r; i <= M; i++) {
        cin >> l >> r;
        queries.push_back({i, l, r});
    }
    mos();
    for(int i = 1; i <= M; i++)
        cout << res[i] << '\n';
    return 0;
}