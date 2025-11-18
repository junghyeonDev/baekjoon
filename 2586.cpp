// https://www.acmicpc.net/problem/2586
// 소방차
// dp, 그리디
//  -> slope trick or 함수 개형을 이용한 최적화(참고 : https://howtoliveworldnice.tistory.com/458)
// 함수의 중첩 호출 과정에서 depth 을 연상
// dist 오름차순으로 순회
//  - PUMP 이면 Object 추가 후 depth 증가
//  - FIRE_TRUCK 이면 depth 감소 후 Object 추가
//  => 같은 depth 에는 PUMP 와 FIRE_TRUCK 이 교차로 존재
// Object 가 존재하는 각 depth 에 대해 min_dist 계산
//  - 갯수가 짝수이면 순서대로 매칭한 것이 최솟값
//  - 갯수가 홀수이면 수가 많은 type 중 하나를 제외 후 순서대로 매칭한 것 중 최솟값

#include <iostream>
#include <vector>
#define PUMP 0
#define FIRE_TRUCK 1
#define MAX 100000
using namespace std;

struct Object {
    int pos, type;
    bool operator<(const Object &o) const {
        return (pos == o.pos ? type < o.type : pos < o.pos);
    }
};

int P, F, X, result = 0;
vector<Object> road, stack[2 * MAX + 1];

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    // input
    cin >> P >> F;
    for(int i = 0; i < P; i++) {
        cin >> X;
        road.push_back({X, PUMP});
    }
    for(int i = 0; i < F; i++) {
        cin >> X;
        road.push_back({X, FIRE_TRUCK});
    }

    // calculate stack
    sort(road.begin(), road.end());
    int depth = MAX;
    for(Object &o : road) {
        if(o.type == PUMP) {
            stack[depth++].push_back(o);
        } else if(o.type == FIRE_TRUCK) {
            stack[--depth].push_back(o);
        }
    }

    // add min_dist from each depth
    for(depth = 0; depth <= 2 * MAX; depth++) {
        vector<Object> &cur = stack[depth];

        // empty
        if(cur.size() == 0) {
            continue;
        }

        // 짝수
        int min_dist = 0, dist;
        for(int i = 1; i < cur.size(); i += 2) { // 순서대로 매칭, PUMP 와 FIRE_TRUCK 중 작거나 같은 수의 Object
            min_dist += (cur[i].pos - cur[i - 1].pos);
        }
        if(cur.size() % 2 == 0) { // Object 가 짝수개이면 순서대로 매칭한 것이 최단 거리
            result += min_dist;
            continue;
        }

        // 홀수
        dist = min_dist;
        for(int i = cur.size() - 2; i >= 1; i -= 2) { // 위에서 매칭한 것과 역순(순서대로 매칭되어있으므로)
            dist = dist + (cur[i + 1].pos - cur[i].pos) - (cur[i].pos - cur[i - 1].pos); // 기존의 연결을 끊고 이웃한 다른 Object 와 연결
            min_dist = min(min_dist, dist);
        }
        result += min_dist;
    }
    cout << result;
    return 0;
}