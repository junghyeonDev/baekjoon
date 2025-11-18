#include <iostream>
#include <algorithm>
using namespace std;
int N, M;
int arr[9];
int input[9];
int value[9];
bool visited[9];

bool isCalled(int arr[9], int len, int num) {
    bool isCalled = false;
    for(int i = 0; i < len; i++) {
        if(arr[i] == num) {
            isCalled = true;
        }
    }
    return isCalled;
}

void dfs(int depth) {
    if(depth == M) {
        for(int i = 0; i < M; i++) {
            cout << arr[i] << ' ';
        }
        cout << '\n';
        return;
    }

    int called[9] = {0};
    int num_called = 0;
    for(int i = 1; i <= N; i++) {
        if(!visited[i] && (value[i] >= arr[depth - 1] || depth == 0) && !isCalled(called, num_called, value[i])) {
            visited[i] = true;
            called[num_called++] = value[i];
            arr[depth] = value[i];
            dfs(depth + 1);
            visited[i] = false;
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        cin >> input[i];
    }
    sort(input, input + N);
    for(int i = 0; i < N; i++) {
        value[i + 1] = input[i];
    }
    dfs(0);
    return 0;
}