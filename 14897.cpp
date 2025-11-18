// https://www.acmicpc.net/problem/14897
// 서로 다른 수와 쿼리 1
// 오프라인 쿼리, mo's, 값/좌표 압축

#include <iostream>
#include <algorithm>
#include <cmath>
#include <map>
#include <vector>
using namespace std;

struct query {
    int idx, left, right;
};

int N, M, sq, arr[1000001], res[1000001];
vector<query> queries;
map<int,int> idx;

bool cmp_sqrt(const query &q1, const query &q2) {
	if(q1.left / sq != q2.left / sq)
		return q1.left / sq < q2.left / sq;
	return q1.right < q2.right;
}

void mos() {
	sq = sqrt(N);
	sort(queries.begin(), queries.end(), cmp_sqrt);

    int cnt_diff = 0, l = queries[0].left, r = queries[0].right;
    vector<int> cnt(1'000'001, 0);
    for(int i = l; i <= r; i++) {
        if(cnt[arr[i]] == 0)
            cnt_diff++;
        cnt[arr[i]]++;
    }
    res[queries[0].idx] = cnt_diff;

    for(int i = 1; i < M; i++) {
        int nl = queries[i].left, nr = queries[i].right;
        while(l < nl) {
            cnt[arr[l]]--;
            if(cnt[arr[l]] == 0)
                cnt_diff--;
            l++;
        }
        while(l > nl) {
            l--;
            if(cnt[arr[l]] == 0)
                cnt_diff++;
            cnt[arr[l]]++;
        }
        while(r < nr) {
            r++;
            if(cnt[arr[r]] == 0)
                cnt_diff++;
            cnt[arr[r]]++;
        }
        while(r > nr) {
            cnt[arr[r]]--;
            if(cnt[arr[r]] == 0)
                cnt_diff--;
            r--;
        }
        res[queries[i].idx] = cnt_diff;
    }	
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);
    
	cin >> N;
	for(int i = 1, num; i <= N; i++) {
		cin >> num;
		if(idx.find(num) == idx.end()) {
			idx[num] = idx.size();
		}
		arr[i] = idx[num];
	}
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