from day2 import is_valid_asc
from day2 import is_valid_desc

input = []

def is_valid_desc_2(line) -> bool:
    if is_valid_desc(line):
        return True
    for i in range(len(line)):
        if is_valid_desc(line[:i] + line[i+1:]):
            return True
    return False

def is_valid_asc_2(line) -> bool:
    if is_valid_asc(line):
        return True
    for i in range(len(line)):
        if is_valid_asc(line[:i] + line[i+1:]):
            return True
    return False

def parseline(line: str):
    return [int(x) for x in line.split(" ")]

with open("input.txt", "r+") as file:
    for line in file.readlines():
        input.append(parseline(line))

sum = 0
for line in input:
    if is_valid_desc_2(line) or is_valid_asc_2(line):
        sum += 1

print(sum)