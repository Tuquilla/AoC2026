def find_number(start: int) -> int:
    acc = start

    with open('input.txt') as f:
        s = f.readlines()
        counter = 0

        for line in s:
            line.strip()
            line = line.split(' = ')[1]
            if 'if acc' in line:
                if 'acc >' in line:
                    threshold = int(line.split(' if acc > ')[1])
                    line = line.split(' if acc > ')[0]
                    if acc <= threshold:
                        continue
                if 'acc <' in line:
                    threshold = int(line.split(' if acc < ')[1])
                    line = line.split(' if acc < ')[0]
                    if acc >= threshold:
                        continue

            if ' + ' in line:
                addition = int(line.split(' + ')[1])
                acc = acc + addition
            if ' - ' in line:
                substraction = int(line.split (' - ')[0])
                acc = substraction - acc

    return acc


# part 1
print(f'Location is: {find_number(2026)}')

# part 2
x = set()
for value in range(0,3154962):
    id = find_number(value)
    if id == 2026:
        x.add(value)

print(f'There are {len(x)} IDs')



