import math
import sys
from pathlib import Path

outputs_folder =  Path(__file__).resolve().parent.parent / "outputs"
outputs_folder.mkdir(parents=True, exist_ok=True)

class FixedPointFormat:
    def __init__(self, M, N, signed = True):
        # M integer bits, N fractional bits
        self.M = M
        self.N = N
        self.signed = signed
    def __call__(self, value):
         return FixedPointValue(math.floor(value * (2 ** self.N)), self)


class FixedPointValue:
    def __init__(self, value, format):
        self.format = format
        self.value = value

    def __str__(self):
        return f"{self.value / (2 ** self.format.N)}"
    
    def __mul__(self, other):
        return FixedPointValue(self.value * other.value, FixedPointFormat(self.format.M + other.format.M, self.format.N + other.format.N, self.format.signed and other.format.signed))
    
    def __add__(self, other):
        if self.format.N != other.format.N:
            raise ValueError("Fixed-point fractional bits must match")
        signed = self.format.signed and other.format.signed
        return FixedPointValue(self.value + other.value, FixedPointFormat(max(self.format.M, other.format.M), self.format.N, signed))
    
    def __sub__(self, other):
        if self.format.N != other.format.N:
            raise ValueError("Fixed-point fractional bits must match")
        signed = self.format.signed and other.format.signed
        return FixedPointValue(self.value - other.value, FixedPointFormat(max(self.format.M, other.format.M), self.format.N, signed))

    def __le__(self, other):
        return self.value  <= other * (2 ** self.format.N)

    def __gt__(self, other):
        return self.value > other * (2 ** self.format.N)
    
    def convert(self, M, N):
        Mdifference = self.format.M - M
        Ndifference = self.format.N - N

        if Ndifference > 0:
            value = self.value // (2 ** Ndifference)
        elif Ndifference < 0:
            value = self.value * (2 ** (-Ndifference))
        else:
            value = self.value

        if Mdifference > 0:
            # less M bits, need wrapping
            for i in range(Mdifference):
                if value < -2 ** (self.format.M - i + N - 2):
                    value = value + 2 ** (self.format.M - i + N - 1)
                elif value >= 2 ** (self.format.M - i + N - 2):
                    value = value - 2 ** (self.format.M - i + N - 1)
                else:
                    value = value
        return FixedPointValue(value, FixedPointFormat(M, N))


#M, N, width, height, i_limit as inputs
#mandelbrot_fixed M N width height i_limit
M = int(sys.argv[1])
N = int(sys.argv[2])
width = int(sys.argv[3])
height = int(sys.argv[4])
i_limit = int(sys.argv[5])

Q_Delta = FixedPointFormat(0, 32, False) # QMN size for xdelta, ydelta

Q_Pixel_x = FixedPointFormat(math.ceil(math.log2(width)), 0, False) # px size
Q_Pixel_y = FixedPointFormat(math.ceil(math.log2(height)), 0, False) #py size

Q_ABconstant = FixedPointFormat(2, 32) #QMN size for constant in a, b equations
Q_Complex = FixedPointFormat(2, N) # QMN size for a, b

q_Yconstant = FixedPointFormat(3,0, True)
Q_Coord_x = FixedPointFormat(math.ceil(math.log2(width)) + 2, 24)
Q_Coord_y = FixedPointFormat(math.ceil(math.log2(height)) + 2, 24)

QM_N = FixedPointFormat(M, N) # QMN size for x, y
Q2M_2N = FixedPointFormat(2 * M, 2 * N) # QMN size for x^2, y^2, xy

def pixel_to_complex(px, py, width, height):
    xdelta = Q_Delta(3 / width)
    ydelta = Q_Delta(2.25 / height)

    px = Q_Pixel_x(px)
    py = Q_Pixel_y(py)
    
    a = (Q_ABconstant(-2) + px * xdelta).convert(2, N)
    b = (Q_ABconstant(1.125) - py * ydelta).convert(2, N)
    return a, b


def escape_iterations(px, py, width, height, i_limit):
    a, b = pixel_to_complex(px, py, width, height)

    x = QM_N(0)
    y = QM_N(0)

    escape_value = Q2M_2N(0)

    i = 0

    while i < i_limit and escape_value <= 4:
        x, y = (x * x - y * y + a.convert(2, 2 * N)).convert(M, N), (q_Yconstant(2) * x * y + b.convert(2, 2 * N)).convert(M, N)
        escape_value = x * x + y * y
        i += 1
    return  i, True if escape_value > 4 else False


def generate_image (width, height, M, N, i_limit):
    with open(outputs_folder / f"mandelbrot_fixed_{width}_{height}_M={M}_N={N}_{i_limit}.txt", "w") as file:
        for j in range(height):
            row = []
            for i in range(width):
                iterations, escaped = escape_iterations(i, j, width, height, i_limit)
                row.append(str(iterations))
            file.write(" ".join(row) + "\n")

generate_image(width, height, M, N, i_limit)


