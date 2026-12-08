from collections import Counter

left = []; right = []
with open("input1.txt", "r+") as file:
    for line in file.readlines():
        lr = line.split("   ")
        left.append(lr[0])
        right.append(lr[1][:-1])

left = Counter(left)
right = Counter(right)
sum = 0

for e in left:
    
    sum += int(e) * (right[e] or 0)

print(sum)