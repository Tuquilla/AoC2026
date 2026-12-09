seed: str
start: int
length: int
step = 1

def recursvie(seed: str, start: int, length: int, step: int) -> str:
    if len(seed) >= (start + length):
        return seed[start-1:start-1+length]

    for i in range((2 * step)-2, step-2, -1):
        seed += seed[i]
    step += 1

    return recursvie(seed, start, length, step)


with open('test_input.txt') as f:
    s = f.readlines()
    counter = 0
    for line in s:
        line = line.strip()
        if counter == 0:
            seed = line.split(': ')[1]
            print(seed)
        if counter == 1:
            start = int(line.split(': ')[1])
            print(start)
        if counter == 2:
            length = int(line.split(': ')[1])
            print(length)
            
        counter += 1
        

        
# Part 1
# seed_part2 = seed
# password = recursvie(seed, start, length, step)
# print(f'Password is {password}')

# Part 2
seed_length = len(seed)
step = 1
while seed_length < (start + length):
    substring = seed[step-1:2*step-1]
    seed += substring[::-1]
    seed_length += step
    step += 1

print(f'Password is: {seed[start-1:start-1+length]}')