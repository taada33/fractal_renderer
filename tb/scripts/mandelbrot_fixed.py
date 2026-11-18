import math
import sys

class FixedPointFormat:
    def __init__(self, M, N):
        # M integer bits, N fractional bits
        self.M = M
        self.N = N
    def __call__(self, value):
         return FixedPointValue(math.floor(value * (2 ** self.N)), self)


class FixedPointValue:
    def __init__(self, value, format):
        self.format = format
        self.value = value

    def __str__(self):
        return f"{self.value / (2 ** self.format.N)}"
    
    def __mul__(self, other):
        return FixedPointValue(self.value * other.value, FixedPointFormat(self.format.M + other.format.M, self.format.N + other.format.N))
    
    def __add__(self, other):
        if self.format.N != other.format.N or self.format.M != other.format.M:
            raise ValueError("Fixed-point formats must match")
        return FixedPointValue(self.value + other.value, self.format)
    
    def __sub__(self, other):
        if self.format.N != other.format.N or self.format.M != other.format.M:
            raise ValueError("Fixed-point formats must match")
        return FixedPointValue(self.value - other.value, self.format)
    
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
if len(sys.argv) < 3:
    raise ValueError("Need to specify Q_M_N precision")

elif len(sys.argv) == 4:
    raise ValueError("If width specified, need to specify height as well")
M = int(sys.argv[1])
N = int(sys.argv[2])
width = int(sys.argv[3]) if len(sys.argv) > 3 else 320
height = int(sys.argv[4]) if len(sys.argv) > 4 else 240
i_limit = int(sys.argv[5]) if len(sys.argv) > 5 else 64



