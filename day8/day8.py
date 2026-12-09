seed: str
start: int
length: int

def recursvie(seed: str, start: int):
    if len(seed) >= start:
        return seed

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