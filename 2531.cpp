// https://www.acmicpc.net/problem/2531
// 회전 초밥
// 투 포인터, 슬라이딩 윈도우

#include <iostream>
#include <queue>
#include <map>
using namespace std;

typedef struct sliding_window {
    queue<int> dish;
    map<int,int> container;
    int coupon;
    void push(int n) {
        dish.push(n);
        if(container.find(n) == container.end()) {
            container.insert({n, 1});
        } else {
            container[n]++;
        }
    }
    void pop() {
        int n = dish.front();
        dish.pop();
        auto iter = container.find(n);
        if(iter->second == 1) {
            container.erase(iter);
        } else {
            container[n]--;
        }
    }
    int get_num_sushi_type() {
        return container.size() + (container.find(coupon) == container.end() ? 1 : 0);
    }
} Sliding_Window;

int N, d, k, c, result;
Sliding_Window sw;

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> d >> k >> c;
    int* input = new int[N];
    int* selected = new int[k];
    sw.coupon = c;
    
    for(int i = 0; i < N; i++) {
        cin >> input[i];
    }

    for(int i = N - k + 1; i < N; i++) {
        sw.push(input[i]);
    }
    sw.push(input[0]);
    result = sw.get_num_sushi_type();
    
    for(int i = 1; i < N; i++) {
        sw.push(input[i]);
        sw.pop();
        int num_sushi_type = sw.get_num_sushi_type();
        if(result < num_sushi_type) {
            result = num_sushi_type;
        }
    }

    cout << result;
    delete[] input;
    delete[] selected;
    return 0;
}