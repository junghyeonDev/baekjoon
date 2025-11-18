// https://www.acmicpc.net/problem/2836
// 수상 택시
// 스위핑
// 모든 출발과 도착 위치는 0 ~ M 사이이므로 정방향 이동 요청은 무시하고
// 역방향 이동 요청에 대해서 최소로 이동하기 위해
// 스위핑으로 역방향 이동 요청 구간의 길이를 구하면 된다.

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;
int N, M;
vector<pair<int,int>> backward;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        int from, to;
        cin >> from >> to;
        if(from > to) {
            backward.push_back({to, from});
        }
    }
    sort(backward.begin(), backward.end());
    int last = 0;
    long long len = 0;
    for(pair<int,int> &p : backward) {
        int from = p.first, to = p.second;
        if(last < from) { // last 와 연결불가
            len += to - from;
            last = to;
            continue;
        }
        if(last < to) { // last 갱신 필요한 경우
            len += to - last;
            last = to;
        }
    }
    cout << (long long)M + 2 * len; // 정방향 0->M 이동 + 역방향 len 만큼 왕복 이동
    return 0;
}