import math
import sys
from pathlib import Path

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
        return str(self.value)
    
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

def pixel_to_complex(px, py, width, height, N):
    Q_Delta = FixedPointFormat(0, 32, False) # QMN size for xdelta, ydelta

    Q_Pixel_x = FixedPointFormat(math.ceil(math.log2(width)), 0, False) # px size
    Q_Pixel_y = FixedPointFormat(math.ceil(math.log2(height)), 0, False) # py size

    Q_ABconstant = FixedPointFormat(2, 32) #QMN size for constant in a, b equations


    xdelta = Q_Delta(3 / width)
    ydelta = Q_Delta(2.25 / height)

    px = Q_Pixel_x(px)
    py = Q_Pixel_y(py)
    
    a = (Q_ABconstant(-2) + px * xdelta).convert(2, N)
    b = (Q_ABconstant(1.125) - py * ydelta).convert(2, N)
    return a, b

def mandelbrot_iteration(x, y, a, b, M, N):
    q_Yconstant = FixedPointFormat(3,0, True)
    x, y = (x * x - y * y + a.convert(2, 2 * N)).convert(M, N), (q_Yconstant(2) * x * y + b.convert(2, 2 * N)).convert(M, N)
    return x, y, x * x + y * y

def escape_iterations(px, py, width, height, i_limit):
    a, b = pixel_to_complex(px, py, width, height, N)

    x = QM_N(0)
    y = QM_N(0)

    escape_value = Q2M_2N(0)

    i = 0

    while i < i_limit and escape_value <= 4:
        x, y, escape_value = mandelbrot_iteration(x, y, a, b, M, N)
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

def pixel_trace(px, py):
    with open(outputs_folder / f"mandelbrot_fixed_pixel_{width}_{height}_M={M}_N={N}_{i_limit}_px{px}_py{py}.txt", "w") as file:
        a, b = pixel_to_complex(px, py, width, height, N)

        x = QM_N(0)
        y = QM_N(0)
        escape_value = Q2M_2N(0)
        i = 0

        file.write(f"{x} {y}" + "\n")
        while i < i_limit and escape_value <= 4:
            x, y, escape_value = mandelbrot_iteration(x, y, a, b, M, N)
            i += 1
            file.write(f"{x} {y}" + "\n")

def pixel_trace_function(px, py, width, height, M, N, i_limit):
    xtrace = []
    ytrace = []

    a, b = pixel_to_complex(px, py, width, height, N)

    QM_N = FixedPointFormat(M, N) # QMN size for x, y
    Q2M_2N = FixedPointFormat(2 * M, 2 * N) # QMN size for x^2, y^2, xy


    x = QM_N(0)
    y = QM_N(0)
    escape_value = Q2M_2N(0)
    
    i = 0
    xtrace.append(x.value)
    ytrace.append(y.value)
    
    while i < i_limit and escape_value <= 4:
        x, y, escape_value = mandelbrot_iteration(x, y, a, b, M, N)
        xtrace.append(x.value)
        ytrace.append(y.value)
        i += 1
    
    return [xtrace, ytrace]



if __name__ == "__main__":    
    #M, N, width, height, i_limit, (tracing, px and py) as inputs
    #mandelbrot_fixed M N width height i_limit -trace px py

    outputs_folder =  Path(__file__).resolve().parent.parent / "outputs"
    outputs_folder.mkdir(parents=True, exist_ok=True)
    M = int(sys.argv[1])
    N = int(sys.argv[2])
    width = int(sys.argv[3])
    height = int(sys.argv[4])
    i_limit = int(sys.argv[5])
    pixel_tracing = "-trace" in sys.argv
    pixelX = int(sys.argv[7]) if pixel_tracing else None
    pixelY = int(sys.argv[8]) if pixel_tracing else None

    Q_Delta = FixedPointFormat(0, 32, False) # QMN size for xdelta, ydelta

    Q_Pixel_x = FixedPointFormat(math.ceil(math.log2(width)), 0, False) # px size
    Q_Pixel_y = FixedPointFormat(math.ceil(math.log2(height)), 0, False) # py size

    Q_ABconstant = FixedPointFormat(2, 32) #QMN size for constant in a, b equations
    q_Yconstant = FixedPointFormat(3,0, True)

    QM_N = FixedPointFormat(M, N) # QMN size for x, y
    Q2M_2N = FixedPointFormat(2 * M, 2 * N) # QMN size for x^2, y^2, xy

    if(pixel_tracing):
        pixel_trace(pixelX, pixelY)
    else:
        generate_image(width, height, M, N, i_limit)