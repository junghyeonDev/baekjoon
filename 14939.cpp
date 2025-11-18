// https://www.acmicpc.net/problem/14939
// 불 끄기
// 그리디 알고리즘, 브루트포스 알고리즘, 비트마스킹 
// 아이디어(불끄는 순서는 무관하다 -> 윗줄부터 한줄씩 -> 아랫줄을 자동결정)
// 첫줄만 브루트포스 + 아랫줄부터 그리디

#include <iostream>
using namespace std;
int result = -1;
bool input[12][12]; // initial input
bool map[12][12]; // light map for each case
int dx[5] = {0, 0, 0, -1, 1};
int dy[5] = {0, -1, 1, 0, 0};

bool* get_brute_force(int num) {
    bool* brute_force = new bool[11];
    for(int i = 10; i >= 1; i--) {
        brute_force[i] = num % 2;
        num /= 2;
    }
    return brute_force;
}

void turn_off(int x, int y) {
    for(int i = 0; i < 5; i++) {
        map[x + dx[i]][y + dy[i]] = !map[x + dx[i]][y + dy[i]];
    }
}

bool row_validity(int row) {
    bool result = true;
    for(int j = 1; j <= 10; j++) {
        if(map[row][j]) {
            result = false;
            break;
        }
    }
    return result;
}

int test(bool* first_row) {
    int test_result = 0;
    for(int i = 0; i <= 11; i++) { // map 초기화
        for(int j = 0; j <= 11; j++) {
            map[i][j] = input[i][j];
        }
    }
    for(int j = 1; j <= 10; j++) {
        if(first_row[j]) {
            turn_off(1, j);
            test_result++;
        }
    }
    for(int i = 2; i <= 10; i++) {        
        for(int j = 1; j <= 10; j++) {
            if(map[i - 1][j]) {
                turn_off(i, j);
                test_result++;
            }
        }
        if(i >= 3) {
            if(!row_validity(i - 2)) {
                return -1;
            }
        }
    }
    return (row_validity(9) && row_validity(10)) ? test_result : -1;
}

void algorithm() {
    bool* brute_force;
    for(int case_number = 0; case_number < 1024; case_number++) {
        brute_force = get_brute_force(case_number);
        int test_result = test(brute_force);
        if((result == -1 && test_result > 0) ||
           (result != -1 && test_result != -1 && result > test_result)) {
            result = test_result;
        }
        delete[] brute_force;
    }
}

int main() {
    cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    char c;
    for(int i = 1; i <= 10; i++) {
        for(int j = 1; j <= 10; j++) {
            cin >> c;
            input[i][j] = (c == 'O');
        }
    }
    algorithm();
    cout << result;
    return 0;
}