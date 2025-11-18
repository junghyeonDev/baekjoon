# https://www.acmicpc.net/problem/1339
# 단어 수학
# 그리디, 정렬

weight = [[i, 0] for i in range(26)]
for _ in range(int(input())):
    n = input()
    for i in range(len(n)):
        weight[ord(n[i]) - ord('A')][1] += 10 ** (len(n) - i - 1)
weight.sort(key=lambda x:x[1],reverse=True)
res = 0
for i in range(9):
    res += weight[i][1] * (9 - i)
print(res)