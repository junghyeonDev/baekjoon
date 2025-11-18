# https://www.acmicpc.net/problem/1241
# 머리 톡톡
# 수학, 정수론

import sys
N = int(sys.stdin.readline())
arr = [0] * N
res = [0] * N
cnt = [0] * 1000001
for i in range(N): # input
    arr[i] = int(sys.stdin.readline())
    cnt[arr[i]] += 1
for i in range(N): # 각 num 에 대해
    k = 1
    while k ** 2 <= arr[i]:
        if arr[i] % k == 0: # 약수 배수 관계
            res[i] += cnt[k] + (cnt[arr[i] // k] if k ** 2 != arr[i] else 0) # 제곱수 조건분기
        k += 1
for n in res:
    print(n - 1) # 자기 자신 제외