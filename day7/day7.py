from dataclasses import dataclass

@dataclass
class Coord:
    x: int
    y: int
    between_1: str
    between_2: str
    coord_from: str
    coord_x_from: int
    coord_y_from: int

data_points = {}

def recursive_file_out(data_points: dict, coord: Coord) -> Coord:

    # break condition
    if coord.x != 0 and coord.y != 0:
        return coord

    if coord.coord_from != '':
        coord_new = recursive_file_out(data_points, data_points[coord.coord_from])
        coord.x = coord_new.x + coord.coord_x_from
        coord.y = coord_new.y + coord.coord_y_from

    if coord.between_1 != '' and coord.between_2 != '':
        coord_new_1 = recursive_file_out(data_points, data_points[coord.between_1])
        coord_new_2 = recursive_file_out(data_points, data_points[coord.between_2])
        coord.x = (coord_new_1.x + coord_new_2.x) / 2
        coord.y = (coord_new_1.y + coord_new_2.y) / 2

    return coord

with open('input.txt') as f:
    s = f.readlines()
    for line in s:
        line = line.strip()
        # get coordinates for existing points
        if 'is at' in line:
            words = line.split(' ')
            x_y = words[-1].split(',')
            coord = Coord(
                x = int(x_y[0]),
                y = int(x_y[1]),
                between_1 = '',
                between_2 = '',
                coord_from = '',
                coord_x_from = 0,
                coord_y_from = 0
            )
            data_points[words[0]] = coord

        if 'from ' in line:
            words = line.split(' is ')
            from_coords = words[-1].split(' from ')
            coord = Coord(
                x = 0,
                y = 0 ,
                between_1='',
                between_2='',
                coord_from = from_coords[-1],
                coord_x_from = int(from_coords[0].split(',')[0]),
                coord_y_from = int(from_coords[0].split(',')[1])
            )
            data_points[words[0]] = coord

        if 'is between' in line:
            words = line.split(' is between ')
            between = words[-1].split(' and ')
            coord = Coord(
                x = 0,
                y = 0 ,
                between_1 = between[0],
                between_2 = between[1],
                coord_from = '',
                coord_x_from = 0,
                coord_y_from = 0
            )
            data_points[words[0]] = coord

# Part 1
recursive_file_out(data_points, data_points['SHOVEL'])
print(f"Location of shovel: x={int(data_points['SHOVEL'].x)}, y={int(data_points['SHOVEL'].y)}")