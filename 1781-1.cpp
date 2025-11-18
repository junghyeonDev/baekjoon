// https://www.acmicpc.net/problem/1781
// 컵라면
// 그리디, 정렬, 우선순위 큐
// 데드라인이 빠른 순서대로 확인하다 나중에 나오는 task 의 보상이 더 큰 경우
// 앞에서 선택한 task 대신 선택할 수 있음

#include <iostream>
#include <algorithm>
#include <queue>
using namespace std;
int N, res;
priority_queue<pair<int,int>> task, solved;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    for(int i = 0, t, v; i < N; i++) {
        cin >> t >> v;
        task.push({-t, v}); // (데드라인 오름차순, 컵라면 수 내림차순)
    }
    while(!task.empty()) {
        int t = -task.top().first, v = task.top().second;
        task.pop();
        if(t > solved.size()) { // solved.size() : solved 의 모든 문제를 풀기 위해 걸리는 시간
            solved.push({-v, t}); // (컵라면 수 오름차순, 데드라인 무관)
        } else if(v > -solved.top().first) {
            solved.pop();
            solved.push({-v, t});
        }
    }
    while(!solved.empty()) {
        res += -solved.top().first;
        solved.pop();
    }
    cout << res;
    return 0;
}