import sys
import subprocess
from pathlib import Path

outputs_folder =  Path(__file__).resolve().parent.parent / "outputs"
scripts_folder = Path(__file__).resolve().parent
outputs_folder.mkdir(parents=True, exist_ok=True)

def load_image(name):
    matrix = []
    with open(outputs_folder / f"{name}", "r") as file:
        for line in file:
            values = line.split()
            row = []
            for value in values:
                row.append(int(value))
            matrix.append(row)
    return matrix

if len(sys.argv) < 3:
    raise ValueError("Need to specify Q_M_N precision")

elif len(sys.argv) == 4:
    raise ValueError("If width specified, need to specify height as well")
M = int(sys.argv[1])
N = int(sys.argv[2])
width = int(sys.argv[3]) if len(sys.argv) > 3 else 320
height = int(sys.argv[4]) if len(sys.argv) > 4 else 240
i_limit = int(sys.argv[5]) if len(sys.argv) > 5 else 64

subprocess.run([sys.executable, scripts_folder / "mandelbrot_fixed.py", f"{M}", f"{N}", f"{width}", f"{height}", f"{i_limit}"], check = True)
subprocess.run([sys.executable, scripts_folder / "mandelbrot_reference.py", f"{width}", f"{height}", f"{i_limit}"], check = True)


matrixFloat = load_image(f"mandelbrot_{width}_{height}_{i_limit}.txt")
matrixFixed = load_image(f"mandelbrot_fixed_{width}_{height}_M={M}_N={N}_{i_limit}.txt")

conflicts = []

for i in range(width):
    for j in range(height):
        if matrixFixed[j][i] != matrixFloat[j][i]:
            conflicts.append({
                "px": i,
                "py": j,
                "fixed_iterations": matrixFixed[j][i],
                "float_iterations": matrixFloat[j][i],
                "iteration_difference": matrixFixed[j][i] - matrixFloat[j][i]
            })

print(f"There were {len(conflicts)} conflicts.")

maxDiff = 0

if len(conflicts) > 0:
    for conflict in conflicts:
        if abs(conflict['iteration_difference']) > maxDiff:
            maxDiff = max(abs(conflict['iteration_difference']), maxDiff)
            xMaxDiff = conflict['px']
            yMaxDiff = conflict['py']
            fixedIterations = conflict['fixed_iterations']
            floatIterations = conflict['float_iterations']

        # print(f"Pixel ({conflict['px']}, {conflict['py']}): Fixed = {conflict['fixed_iterations']}, Float = {conflict['float_iterations']}, Difference = {conflict['iteration_difference']}")
    print(f"Maximum absolute iteration difference: {maxDiff}")
    print(f"Pixel ({xMaxDiff}, {yMaxDiff}): Fixed = {fixedIterations}, Float = {floatIterations}, Difference = {maxDiff}")
