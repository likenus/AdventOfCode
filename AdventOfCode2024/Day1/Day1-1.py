
left = []; right = []
with open("input1.txt", "r+") as file:
    for line in file.readlines():
        lr = line.split("   ")
        print(lr[0])
        print(lr[1][:-1])
        left.append(lr[0])
        right.append(lr[1][:-1])

left = sorted(left)
right = sorted(right)

assert(len(left) == len(right) == 1000)
sum = 0
for i in range(len(left)):
    sum += abs(int(left[i]) - int(right[i]))

print(sum)