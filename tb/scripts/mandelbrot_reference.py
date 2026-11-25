from pathlib import Path
import sys

outputs_folder =  Path(__file__).resolve().parent.parent / "outputs"
outputs_folder.mkdir(parents=True, exist_ok=True)

def pixel_to_complex(px, py, width, height):
    xdelta = 3 / width
    ydelta = 2.25 / height
    
    a = -2 + px * xdelta
    b = 1.125 - py * ydelta
    return a, b

def escape_iterations(px, py, width, height, i_limit):
    a, b = pixel_to_complex(px, py, width, height)

    x = 0.0
    y = 0.0

    escape_value = 0

    i = 0

    while i < i_limit and escape_value <= 4:
        x, y = x ** 2 - y ** 2 + a, 2 * x * y + b
        escape_value = x ** 2 + y ** 2
        i += 1
    return  i, True if escape_value > 4 else False


def generate_image (width, height, i_limit):
    with open(outputs_folder / f"mandelbrot_{width}_{height}_{i_limit}.txt", "w") as file:
        for j in range(height):
            row = []
            for i in range(width):
                iterations, escaped = escape_iterations(i, j, width, height, i_limit)
                row.append(str(iterations))
            file.write(" ".join(row) + "\n")


width = int(sys.argv[1])
height = int(sys.argv[2])
i_limit = int(sys.argv[3])

generate_image(width, height, i_limit)
