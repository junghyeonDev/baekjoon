// https://www.acmicpc.net/problem/1019
// 책 페이지
// 수학, 구현

#include <iostream>
using namespace std;
int N, result[10];

void count(int num, int tens) { // tens = 10 ** n
    while(num) {
        result[num % 10] += tens;
        num /= 10;
    }
}

void count(int from, int to, int tens) { // tens = 10 ** n
    while(from % 10 != 0 && from <= to) {
        count(from++, tens);
    }
    if(from > to) {
        return;
    }
    while(to % 10 != 9 && from <= to) {
        count(to--, tens);
    }
    int cnt = to / 10 - from / 10 + 1;
    for(int i = 0; i < 10; i++) {
        result[i] += cnt * tens;
    }
    count(from / 10, to / 10, tens * 10);    
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N;
    count(1, N, 1);
    for(int i = 0; i < 10; i++) {
        cout << result[i] << ' ';
    }
    return 0;
}