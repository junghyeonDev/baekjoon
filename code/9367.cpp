// https://www.acmicpc.net/problem/9367
// 관리 난항
// 구현, 시뮬레이션
// 자동차 대여 서비스 구현

#include <iostream>
#include <cmath>
#include <map>
#include <string>
using namespace std;

struct Car {
    int price, initial_cost, per_dist;
};

struct Spy {
    int cost;
    string car;
};

int main() {
    int T, N, M;
    cin >> T;
    for(int t = 0; t < T; t++) {
        map<string,Car> cars;
        map<string,Spy> spies;
        cin >> N >> M;
        for(int i = 0; i < N; i++) {
            string name;
            int p, q, k;
            cin >> name >> p >> q >> k;
            cars[name] = {p, q, k};
        }
        for(int i = 0; i < M; i++) {
            int time;
            string name;
            char op;
            cin >> time >> name >> op;
            Spy &spy = spies[name];
            if(op == 'p') {
                string car;
                cin >> car;
                if(spy.cost == -1) {
                    continue;
                }
                if(spy.car != "") {
                    spy.cost = -1;
                    continue;
                }
                spy.car = car;
            } else if(op == 'r') {
                int dist;
                cin >> dist;
                if(spy.cost == -1) {
                    continue;
                }
                if(spy.car == "") {
                    spy.cost = -1;
                    continue;
                }
                spy.cost += cars[spy.car].initial_cost + dist * cars[spy.car].per_dist;
                spy.car = "";
            } else if(op == 'a') {
                int rate;
                cin >> rate;
                if(spy.cost == -1) {
                    continue;
                }
                if(spy.car == "") {
                    spy.cost = -1;
                    continue;
                }
                spy.cost += ceil((double)rate * cars[spy.car].price / 100);
            }
        }
        for(auto &p : spies) {
            string name = p.first;
            Spy spy = p.second;
            cout << name << ' ';
            if(spy.cost == -1 || spy.car != "") {
                cout << "INCONSISTENT" << '\n';
            } else {
                cout << spy.cost << '\n';
            }
        }
    }
    return 0;
}