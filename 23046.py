import sys

Q = sys.stdin.readline().rstrip()
block = Q.split('-')
while '' in block: block.remove('')

# length = [0, 0]
# for i in range(len(block)):
#     length[(i % 2) == 0] += len(block[i])

tri = [[0,0], [0,0]]
quad = []
idx = [0, 0]
for i in range(len(block)):
    rev = (i % 2 != 0) # reversed : i = 1,3,5,...
    cur_quad = ['',0,0] # [수,11...1,10**k]
    for j in range(len(block[i])):
        tri[rev][0] = (tri[rev][0] * 10 + int(block[i][j]))
        tri[rev][1] += int(block[i][j])
        cur_quad[0] = (block[i][j] + cur_quad[0])
        cur_quad[1] = (cur_quad[1] * 10 + 1)
        if cur_quad[2] == 0:
            cur_quad[2] = sum(idx) + 1
        idx[rev] += 1
    if i + 1 < len(block):
        cur_quad[0] = int(cur_quad[0])
        quad.append(cur_quad)

tri_even = (tri[0][0] * 10 - tri[0][1]) // 9
tri_odd = (tri[1][0] * 10 - tri[1][1]) // 9
sum_quad = 0
for num,ones,tens in quad:
    sum_quad += num * ones * (10 ** tens)
print(tri_even + tri_odd + sum_quad)