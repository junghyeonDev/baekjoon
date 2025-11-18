#include <iostream>
#include <algorithm>
using namespace std;
int N, M;
int arr[9];
int input[9];
int value[9];
bool visited[9];
int N_abbr = 0;

bool isDuplicated(int num) {
    bool result = false;
    for(int i = 0; i < N_abbr; i++) {
        if(input[i] == num) {
            result = true;
            break;
        }
    }
    return result;
}

void dfs(int depth) {
    if(depth == M) {
        for(int i = 0; i < M; i++) {
            cout << arr[i] << ' ';
        }
        cout << '\n';
        return;
    }

    for(int i = 1; i <= N_abbr; i++) {
        if(value[i] >= arr[depth - 1] || depth == 0) {
            arr[depth] = value[i];
            dfs(depth + 1);
        }
    }
}

int main() {
	cin.tie(NULL);
	cout.tie(NULL);
	ios_base::sync_with_stdio(false);

    cin >> N >> M;
    for(int i = 0; i < N; i++) {
        int input_value;
        cin >> input_value;
        if(!isDuplicated(input_value)) {
            input[N_abbr++] = input_value;
        }
    }
    sort(input, input + N_abbr);
    for(int i = 0; i < N_abbr; i++) {
        value[i + 1] = input[i];
    }
    dfs(0);
    return 0;
}