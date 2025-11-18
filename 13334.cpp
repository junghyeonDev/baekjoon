// https://www.acmicpc.net/problem/13334
// 철로
// 정렬, 스위핑, 우선순위 큐
// 검사 구간 : lines[i] - L ~ lines[i]
// pq push (to,from) 오름차순
// pq pop (from,to) 오름차순
// pq 의 max size 출력

#include <iostream>
#include <algorithm>
#include <queue>
#include <vector>
using namespace std;

struct Line {
    int from, to;
    bool operator<(const Line& l) const { // (from,to) 오름차순 정렬
        return from == l.from ? to > l.to : from > l.from;
    }
};

bool cmp(const Line& l1, const Line& l2) { // (to,from) 오름차순 정렬
    return l1.to == l2.to ? l1.from < l2.from : l1.to < l2.to;
}

int N, L, arr[100000][2], res = 0;
vector<Line> lines;
priority_queue<Line> pq;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0, A, B; i < N; i++) {
        cin >> A >> B;
        lines.push_back({min(A, B), max(A, B)});
    }
    cin >> L;
    sort(lines.begin(), lines.end(), cmp);
    for(int i = 0; i < N; i++) {
        if(lines[i].to - lines[i].from > L) {
            continue;
        }
        pq.push(lines[i]);
        while(!pq.empty() && pq.top().from < lines[i].to - L) {
            pq.pop();
        }
        res = max(res, (int)pq.size());
    }
    cout << res;
    return 0;
}