from typing import List


input = []

def parseline(line: str) -> List[int]:
    return [int(x) for x in line.split(" ")]

def is_valid_desc(line) -> bool:
    a = line[0]
    for x in line[1:]:
        if a <= x:
            return False
        if a - x > 3:
            return False
        a = x
    return True

def is_valid_asc(line) -> bool:
    a = line[0]
    for x in line[1:]:
        if a >= x:
            return False
        if x - a > 3:
            return False
        a = x
    return True

with open("input.txt", "r+") as file:
    for line in file.readlines():
        input.append(parseline(line))

sum = 0
for line in input:
    if is_valid_desc(line) or is_valid_asc(line):
        sum += 1

print(sum)