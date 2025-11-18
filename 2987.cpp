// https://www.acmicpc.net/problem/2987
// 사과나무
// 볼록 다각형 내부의 점 판정
// 볼록 다각형(boundary) 내부 + 경계선에 걸친 점의 개수 출력

#include <iostream>
#include <iomanip>
#include <cmath>
using namespace std;

struct Point {
    int x, y;
};

int N, result;
double area;
Point boundary[3];

istream& operator>> (istream &is, Point &p) {
    is >> p.x >> p.y;
    return is;
}

int ccw(Point &p1, Point &p2, Point &p3) {
    return p1.x * p2.y + p2.x * p3.y + p3.x * p1.y - (p2.x * p1.y + p3.x * p2.y + p1.x * p3.y);
}

bool is_inside(Point &p) { // include line
    int cp[3];
    for(int i = 0; i < 3; i++) {
        cp[i] = ccw(boundary[i], boundary[(i + 1) % 3], p);
    }
    return (cp[0] >= 0 && cp[1] >= 0 && cp[2] >= 0) || (cp[0] <= 0 && cp[1] <= 0 && cp[2] <= 0);
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    for(int i = 0; i < 3; i++) {
        cin >> boundary[i];
    }
    cin >> N;
    for(int i = 0; i < N; i++) {
        Point p;
        cin >> p;
        if(is_inside(p)) {
            result++;
        }
    }
    area = (double)abs(boundary[0].x * (boundary[1].y - boundary[2].y) + boundary[1].x * (boundary[2].y - boundary[0].y) + boundary[2].x * (boundary[0].y - boundary[1].y)) / 2;
    cout << std::setprecision(1) << std::fixed << area << '\n';
    cout << result;
    return 0;
}