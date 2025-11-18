// https://www.acmicpc.net/problem/1186
// 직사각형 색칠하기
// 그리드, 정렬, 값/좌표 압축
// 많은 조건 분기로 두 직사각형이 겹치는 모든 경우를 처리하거나
// 아래와 같이 N <= 50 임을 이용해 100 * 100 으로 좌표 압축

#include <iostream>
#include <algorithm>
#include <vector>
using namespace std;

int N, K, grid_x[100], grid_y[100], visited[100][100];
vector<int> x, y;

struct rectangle {
    int idx, x1, y1, x2, y2;
    int grid_x1, grid_y1, grid_x2, grid_y2;
    int area;
    bool operator<(const rectangle &r) const {
        if(area == r.area) return idx < r.idx; // 너비 같으면 사전순
        return area > r.area;
    }
}; vector<rectangle> v;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> K;
    v.resize(N);
    for(int i = 0; i < N; i++) {
        rectangle &rec = v[i];
        rec.idx = i + 1;
        cin >> rec.x1 >> rec.y1 >> rec.x2 >> rec.y2;
        x.push_back(rec.x1); x.push_back(rec.x2);
        y.push_back(rec.y1); y.push_back(rec.y2);
    }
    sort(x.begin(), x.end()); sort(y.begin(), y.end());
    for(int idx = N - 1; idx >= 0; idx--) { // 번호 큰 것부터 색칠
        rectangle &rec = v[idx];
        int nx1 = lower_bound(x.begin(), x.end(), rec.x1) - x.begin();
        int ny1 = lower_bound(y.begin(), y.end(), rec.y1) - y.begin();
        int nx2 = lower_bound(x.begin(), x.end(), rec.x2) - x.begin();
        int ny2 = lower_bound(y.begin(), y.end(), rec.y2) - y.begin();
        for(int i = nx1; i < nx2; i++)
            for(int j = ny1; j < ny2; j++) {
                if(visited[i][j]) continue;
                visited[i][j] = 1;
                rec.area += (x[i + 1] - x[i]) * (y[j + 1] - y[j]);
            }
    }
    sort(v.begin(), v.end());
    vector<int> result;
    for(int i = 0; i < K; i++)
        result.push_back(v[i].idx);
    sort(result.begin(), result.end());
    for(int n : result)
        cout << n << ' ';
    return 0;
}