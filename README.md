# FPGA Mandelbrot Renderer

A work-in-progress **SystemVerilog** Mandelbrot fractal renderer for the **Digilent Basys 3 (Xilinx Artix-7)** FPGA development board.

The project explores fixed-point numerical accuracy, iterative arithmetic, simulation and verification, and a planned parallel computation architecture feeding a VGA framebuffer. RTL development and simulation use **AMD Vivado/XSim**.

## Project status

**In development.** The Mandelbrot math engine and Python numerical reference models are under active development. The Python tools include a floating-point reference, a configurable fixed-point model, pixel-by-pixel comparison, and a per-pixel iteration trace.

**Numerical milestone:** at **512 × 384**, **Q4.30** fixed-point iteration arithmetic produced **zero escape-count differences across all 196,608 pixels** against the Python floating-point reference at a 64-iteration limit. This is a result for the tested Python models and viewport; it does **not** establish that the existing RTL implements Q4.30 or that RTL/Python parity has been verified.

The current RTL began with **Q4.14** arithmetic and a **320 × 240** image. Updating the RTL and its testbench to match the selected numerical design is the next phase. The proposed pixel scheduler, parallel engines, framebuffer, and VGA integration have **not** yet been implemented as a working real-time display system.

## Mandelbrot mathematics

For a complex coordinate $c = a + bi$:

$$
z_{n+1} = z_n^2 + c, \qquad z_0 = 0
$$

With $z = x + yi$:

$$
x_{n+1} = x_n^2 - y_n^2 + a
$$

$$
y_{n+1} = 2x_ny_n + b
$$

A pixel escapes when $x^2 + y^2 > 4$; otherwise it is evaluated up to the iteration limit. The eventual display will map escape iteration counts to colors.

## Image dimensions and fixed-point precision

### Why the resolution changed

The original development resolution was **320 × 240**, with this 4:3 complex-plane viewport:

- Real axis: **−2 to +1** (span 3)
- Imaginary axis: **+1.125 to −1.125** (span 2.25)

Pixel mapping is:

$$
a = -2 + px\left(\frac{3}{\text{width}}\right)
$$

$$
b = 1.125 - py\left(\frac{2.25}{\text{height}}\right)
$$

At 320 × 240, both increments equal $3/320 = 0.009375$. Because the denominator contains a factor of 5, this increment **cannot be represented exactly with any finite number of binary fractional bits**. Quantizing the increment before multiplying by a pixel index introduces a small coordinate error, which can change escape iteration counts at sensitive pixels.

To avoid *coordinate-increment* quantization for this viewport, two alternative 4:3 resolutions were tested:

| Resolution | Pixels | Horizontal and vertical increment | Binary representation |
| --- | ---: | --- | --- |
| 320 × 240 (original) | 76,800 | $3/320$ | Repeating; inexact |
| 256 × 192 (tested) | 49,152 | $3/256$ | Exact with ≥8 fractional bits |
| **512 × 384 (larger tested target)** | **196,608** | **$3/512$** | **Exact with ≥9 fractional bits** |

For 512 × 384, $2.25/384 = 3/512$ as well. Thus, **both** coordinate increments are exactly representable in a binary fixed-point format such as Q0.32. The viewport offsets −2 and +1.125 are also exactly representable in binary.

**512 × 384 is the proposed higher-detail rendering target** following the precision experiments. The smaller 256 × 192 option remains useful for resource-constrained testing. Both use the same viewport and aspect ratio.

The planned VGA output can initially use **640 × 480 timing** and center a 512 × 384 image with a **64-pixel border on each side** and a **48-pixel border at top and bottom**. Filling the entire VGA active area would require additional scaling or a different display mapping; that is not implemented yet.

### Measured Python floating-point vs. fixed-point accuracy

The comparison script evaluates the escape iteration count of *every pixel* using the same viewport, image dimensions and **64-iteration limit**. A conflict means the floating-point and fixed-point Python models reported different iteration counts for that pixel.

**Original-resolution precision investigation (320 × 240):**

| Iteration format | Coordinate increment format | Conflicting pixels |
| --- | --- | ---: |
| Q4.14 | Q0.24 | 967 |
| Q4.16 | Q0.24 | 509 |
| Q4.18 | Q0.24 | 330 |
| Q4.30 | Q0.24 | 316 |
| Q4.30 | Q0.32 | 61 |
| Q4.32 | Q0.32 | 61 |

The residual conflicts at 320 × 240 motivated changing the resolution rather than simply increasing the iteration fractional width indefinitely. One illustrative case was pixel **(0, 120)**: a tiny nonzero quantized imaginary coordinate changed a boundary escape decision.

**Exactly representable-increment resolutions (64 iterations):**

| Resolution | Iteration format | Conflicting pixels | Maximum absolute iteration difference |
| --- | --- | ---: | ---: |
| 256 × 192 | Q4.27 | **0 / 49,152** | **0** |
| 512 × 384 | Q4.27 | 4 / 196,608 | 3 |
| 512 × 384 | Q4.29 | 1 / 196,608 | 1 |
| **512 × 384** | **Q4.30** | **0 / 196,608** | **0** |

**Result:** Q4.30 was the *smallest tested format reported to achieve zero conflicts* at 512 × 384. The experiment demonstrates full agreement in **escape iteration counts for this specific raster, viewport and iteration limit**. It does not prove exact agreement of every intermediate numerical value, or of arbitrary zoom levels, viewports or iteration limits. Intermediate values are still quantized to the selected format.

### Hardware precision implications

| Quantity | Original RTL / initial design | Python experiment / proposed direction |
| --- | --- | --- |
| Iteration state `x`, `y` | Signed **Q4.14** (18 bits) | **Q4.30** (34 bits) gave zero conflicts at 512 × 384 |
| Full `x²`, `y²`, `xy` products | **Q8.28** (36 bits) | **Q8.60** (68 bits) for full-width Q4.30 products |
| Coordinate increments | Earlier RTL mapping used **24 fractional bits** | Python comparison uses **Q0.32**; $3/512$ is exact |
| Pixel raster | **320 × 240** | **512 × 384** higher-detail tested target |
| Per-pixel iteration limit | **64** | **64** in the reported accuracy experiments |
| Clock | Basys 3 **100 MHz** onboard source | Timing/resource feasibility to be established |

Q4.30 is **numerically validated in Python**, but not yet demonstrated as a practical FPGA implementation. The wider multipliers, pipeline stages, resource usage and maximum frequency must be evaluated before finalizing the RTL precision and engine count. Existing RTL settings and any RTL coordinate-shift logic that assumes 24 fractional bits need to be revisited before claiming equivalence with the Python experiments.

## Repository layout

```text
.
├── rtl/
│   ├── mandelbrot.sv            # Mandelbrot computation (in development)
│   ├── fixed_point_mult.sv      # Fixed-point multiplier
│   └── fractal_top.sv           # Top-level integration (in progress)
├── tb/
│   ├── mandelbrot_tb.sv         # SystemVerilog testbench; update planned
│   ├── mandelbrot_tb_sim.wcfg   # Optional XSim waveform configuration
│   ├── scripts/
│   │   ├── mandelbrot_reference.py  # Python floating-point model
│   │   ├── mandelbrot_fixed.py      # Python fixed-point model and pixel trace
│   │   └── compare_mandelbrot.py   # Pixel-by-pixel model comparison
│   └── outputs/                # Generated matrices, traces and logs (Git-ignored)
├── sim.sh                      # Vivado/XSim simulation helper
└── README.md
```

## Running simulations

### Requirements

- Windows with **AMD Vivado** (developed using Vivado 2025.2)
- **Git Bash**
- Vivado's `bin` directory on `PATH` (`xvlog.bat`, `xelab.bat`, `xsim.bat`)
- **Python 3** for the numerical reference scripts

Run commands from the repository root. The `sim.sh` helper expects `tb/<module>_tb.sv`, compiles it with `rtl/*.sv`, elaborates `<module>_tb`, and starts XSim.

**Run simulation in the terminal:**

```bash
bash sim.sh mandelbrot
```

**Open the XSim GUI:**

```bash
bash sim.sh mandelbrot gui
```

If `tb/mandelbrot_tb_sim.wcfg` exists, the GUI run loads that waveform configuration.

**Write simulation output to a text file:**

```bash
bash sim.sh mandelbrot file
```

Terminal/file modes write compilation and elaboration logs to `tb/outputs/xvlog.log` and `tb/outputs/xelab.log`; file mode writes simulation output to `tb/outputs/mandelbrot_tb_output.txt`.

**Remove ordinary generated files directly under `tb/outputs/`:**

```bash
bash sim.sh clean
```

This does not remove nested directories, hidden files, or XSim's `xsim.dir/`.

## Python numerical verification

The two Python models can be run over the same image, and `compare_mandelbrot.py` reports the number of conflicting pixels and largest escape-count difference.

**Reproduce the higher-detail zero-conflict case:**

```bash
python tb/scripts/compare_mandelbrot.py 4 30 512 384 64
```

**Try the smaller exact-increment raster:**

```bash
python tb/scripts/compare_mandelbrot.py 4 27 256 192 64
```

**Generate a single-pixel fixed-point iteration trace:**

```bash
python tb/scripts/mandelbrot_fixed.py 4 30 512 384 64 -trace 0 192
```

The trace records the pixel and fixed-point format, initial complex coordinates (`a`, `b`), and raw scaled integers for the iterative `x`/`y` state (including iteration 0) until escape or the iteration limit. This data is intended to support future intermediate-value RTL checks. The current Python scripts generate files under `tb/outputs/`.

**Verification distinction:** Zero conflicts between the *two Python models' final escape counts* is a numerical-accuracy milestone. The next verification step is separate: compare RTL intermediate states and escape counts against the Python fixed-point model, using matching formats and coordinate calculations.

## Planned parallel renderer architecture

The long-term goal is to compute many pixels concurrently while keeping scheduling, computation, memory and video output as distinct responsibilities. The following is a **planned architecture**, not a description of completed RTL.

```text
Pixel scheduler
  │  Dispatch pixel coordinate / identity when an engine is ready
  ├──► Mandelbrot engine 0 ──┐
  ├──► Mandelbrot engine 1 ──┤
  ├──►         ...          ├──► Completion handling / write arbitration
  └──► Mandelbrot engine K ──┘        │
                                      ▼
                            Escape-count framebuffer
                                      │
                                      ▼
                         VGA timing + color mapping
                                      │
                                      ▼
                                  VGA output
```

- **Scheduler:** Distributes pixels among multiple Mandelbrot engines. An engine advertises when it can accept work (ready/valid-style interface); the scheduler should send new work only when capacity is available.
- **Independent engines:** Each engine computes the Mandelbrot iterations for assigned pixels, reporting pixel identity, iteration count and completion status. The engine should focus on arithmetic rather than global scheduling, display or memory arbitration.
- **Pipelined arithmetic and pixel interleaving:** A future engine may keep several pixel contexts in flight to reuse a multi-cycle arithmetic pipeline effectively. For example, a five-stage pipeline could accept a new context in successive cycles, with each context carrying its own `x`, `y`, `a`, `b`, iteration count and pixel identity. The number of contexts and actual pipeline depth are design decisions to be evaluated, not established parameters.
- **Out-of-order completions:** Different pixels escape after different numbers of iterations, so engines may finish out of dispatch order. The returned pixel identity determines the correct framebuffer address.
- **Memory interface:** Multiple engine completions may contend for framebuffer writes, while VGA needs predictable reads. Completion buffering, write arbitration, available memory ports, possible banking, and frame-update policy all require investigation.
- **VGA output:** Keep timing generation and color mapping separate from the Mandelbrot engines. Initial display integration may center the 512 × 384 computed image inside a 640 × 480 VGA active region.

The engine count, pipeline structure, achievable pixel throughput, framebuffer organization and resource budget will be decided using simulation, synthesis and timing results on the Basys 3.

## Development roadmap

1. **Update `mandelbrot_tb.sv`:** Replace or supplement the existing `real`-valued comparisons with checks against Python-generated fixed-point reference data, including per-pixel traces.
2. **Establish RTL/Python fixed-point parity:** Verify coordinate mapping, intermediate iteration state, escape tests and final iteration counts at identical widths and parameters. Resolve any mismatches before relying on the model as a golden reference.
3. **Translate the precision experiments into RTL:** Reconcile the proposed 512 × 384 raster and Q4.30/Q0.32 Python settings with the RTL's original Q4.14 and 24-bit coordinate mapping; evaluate whether the higher-precision configuration is feasible on the FPGA.
4. **Measure engine cost and throughput:** Examine multiplier implementation, pipeline depth, timing closure, DSP/LUT/BRAM usage, and the potential benefit of interleaving multiple pixel contexts per engine.
5. **Implement the pixel scheduler and multiple engines:** Define dispatch/ready and completion interfaces; test out-of-order pixel results and backpressure.
6. **Add the framebuffer write path:** Resolve write contention, buffering, memory port constraints and framebuffer addressing.
7. **Integrate VGA timing and color output:** Render stored escape counts on the Basys 3 and evaluate frame-update behavior and visual quality.

## Notes

This is a learning and portfolio project. Numerical experiments guide the design, but neither real-time performance nor RTL parity has yet been demonstrated. Parameters, interfaces and architecture may change as development and hardware measurements progress.
