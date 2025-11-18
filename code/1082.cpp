// https://www.acmicpc.net/problem/1082
// 방 번호
// 그리디
// 가능한 자릿수 많이(단, 모두 0 은 제외)
// 같은 자릿수면 큰 수 우선

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int N, M, price[10], buy[10];
vector<pair<int,int>> v_ori, v;

void solve() {
    sort(v_ori.begin(), v_ori.end());
    for(int i = 0; i < v_ori.size() - 1; i++) {
        pair<int,int> cur = v_ori[i];
        pair<int,int> next = v_ori[i + 1];
        if(cur.first == next.first) { // 가격 동일한데 cur 번호가 next 보다 작은 경우 제외
            continue;
        }
        v.push_back(cur);
    }
    v.push_back(v_ori[v_ori.size() - 1]);
    if(v[0].second == 0) { // 가장 싼 것이 0 인 경우
        if(N == 1 || M < v[1].first) { // 번호가 하나뿐이라면 하나만 구매(0000 == 0) 후 리턴
            buy[0] = 1;
            return;
        }
        // 구매가능하면 다른 것도 하나 구매
        if(v[1].first <= M) {
            buy[v[1].second]++;
            M -= v[1].first;
        }
    }
    buy[v[0].second] = M / v[0].first; // 남은 돈으로 가장 싼 번호 최대로 구매
    M %= v[0].first;
    for(int i = v.size() - 1; i >= 0; i--) {
        for(int j = i - 1; j >= 0; j--) {
            pair<int,int> p_high = v[i]; // 가격 높은 것
            pair<int,int> p_low = v[j]; // 가격 낮은 것
            if(p_high.first > p_low.first && p_high.second <= p_low.second) { // high 가 가격이 높은데 숫자는 작으면 교체x
                continue;
            }
            if(p_high.first == p_low.first) {
                buy[p_high.second] += buy[p_low.second];
                buy[p_low.second] = 0;
                continue;
            }
            int buy_high = min(buy[p_low.second], M / (p_high.first - p_low.first));
            buy[p_high.second] += buy_high;
            buy[p_low.second] -= buy_high;
            M -= (p_high.first - p_low.first) * buy_high;
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0; i < N; i++) {
        cin >> price[i];
        v_ori.push_back({price[i], i});
    }
    cin >> M;
    solve();
    for(int i = N - 1; i >= 0; i--) {
        for(int j = 0; j < buy[i]; j++) {
            cout << i;
        }
    }
    return 0;
}