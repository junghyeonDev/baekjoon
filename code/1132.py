# https://www.acmicpc.net/problem/1132
# 합
# 그리디
# 1339번(단어 수학)에서 A~J 제한 + 첫 자리 0 불가능 조건 추가(적어도 한 알파벳은 수의 가장 처음에 주어지지 않는다)

weight = [[i, 0] for i in range(10)] # A~J
zero = [True] * 10
for _ in range(int(input())):
    n = input()
    zero[ord(n[0]) - ord('A')] = False
    for i in range(len(n)):
        weight[ord(n[i]) - ord('A')][1] += 10 ** (len(n) - i - 1)
idx_zero = -1
min_weight = int(1e14)
for i in range(10):
    if not zero[i]: continue
    if weight[i][1] < min_weight:
        idx_zero = i
        min_weight = weight[i][1]
weight.remove([idx_zero, min_weight]) # 0 가능한 것 중 weight 가장 작은 것
weight.sort(key=lambda x:x[1],reverse=True)
res = 0
for i in range(9):
    res += weight[i][1] * (9 - i)
print(res)