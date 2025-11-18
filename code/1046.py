N, M = map(int, input().split())
m = [input() for _ in range(N)]
wall = 0
slope_set = set([0,0])

# light, wall 파악
for i in range(N):
    for j in range(M):
        if m[i][j] == '*':
            light = [i + 0.5, j + 0.5]
        elif m[i][j] == '#':
            wall += 1

# slope : 상하좌우 꼭짓점
for i in range(2):
    for j in range(2):
        slope_set.add([1 if N * i > light[0] else 0, (M * j - light[1]) / (N * i - light[0])])

print(slope_set)