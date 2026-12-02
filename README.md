# ulf-playground

Small **modal reactors** for [micro-LF](https://micro-lf.org)
([reactor-uc](https://github.com/lf-lang/reactor-uc/tree/micromode)). 
Modal modes are implemented by the micromode runtime extension of reactor-uc.
They run on Linux or macOS.

Each example is one file: the tutorial examples are in [src/tutorial/](src/tutorial), the robot
examples in [src/robot/](src/robot). There is no keyboard: the buttons each example 
presses are scheduled in its `reaction(startup)`, and `@timeout` stops the program. 
Change them to try other cases. 
[src/lib/Display.ulf](src/lib/Display.ulf) prints every line it receives, prefixed 
by its logical time.

## Build and run

```bash
git clone --recurse-submodules <this repository>
cd ulf-playground
export REACTOR_UC_PATH=./reactor-uc
```

Then build and run one example, given by its path in `src/` without `.ulf`:

```bash
make run EXAMPLE=tutorial/InterruptModal
make run EXAMPLE=robot/RobotSquare
```

## Examples

Each example shows one feature of modes. Read them in this order:

| Example | What it shows |
| --- | --- |
| [Turnstile](src/tutorial/Turnstile.ulf) | modes, transitions, one mode active at a time |
| [InterruptModal](src/tutorial/InterruptModal.ulf) | a timer in each mode (Interrupts lab 6.4) |
| [TrafficLight](src/tutorial/TrafficLight.ulf) | timers inside modes restart when the mode is entered |
| [Thermostat](src/tutorial/Thermostat.ulf) | hysteresis, from Lee & Seshia |
| [Toaster](src/tutorial/Toaster.ulf) | pending actions of a mode that is left |
| [MusicBox](src/tutorial/MusicBox.ulf) | `reset` versus `history` transitions |
| [WashingMachine](src/tutorial/WashingMachine.ulf) | modes inside modes |
| [CruiseControl](src/tutorial/CruiseControl.ulf) | connections that change with the mode |
| [Irrigation](src/tutorial/Irrigation.ulf) | `startup` and `shutdown` reactions in a mode |
| [Blink](src/tutorial/Blink.ulf) | no modes: a timer and two reactions, to try the [tracer](#a-runtime-extension-the-tracer) on |

In addition, there are some examples of modal reactors that control a simulated robot. 
They are the modal exercises of the [embedded-lab](https://github.com/lf-lang/embedded-lab) 
course, on a simulated robot ([src/lib/RobotSim.ulf](src/lib/RobotSim.ulf)), which prints where 
it is once per second. Its encoders, gyroscope and accelerometer have a little Gaussian noise, 
from a fixed seed, so every run is the same. Set `noise = 0` for exact readings, or 
change `seed` for another run:

| Example | What it shows |
| --- | --- |
| [RobotDrive](src/robot/RobotDrive.ulf) | toggle between driving and stopped (Robot lab 7.2) |
| [RobotSquare](src/robot/RobotSquare.ulf) | drive in a square with encoders and gyroscope (Robot lab 7.4) |
| [RobotAvoid](src/robot/RobotAvoid.ulf) | the square, backing off from obstacles (Robot lab 7.5) |
| [HillLineAvoid](src/robot/HillLineAvoid.ulf) | avoid the dark edges of a ramp (Hill Climb lab 8.2) |
| [HillClimb](src/robot/HillClimb.ulf) | climb, turn around, drive down (Hill Climb lab 8.3) |
| [TrackFollow](src/robot/TrackFollow.ulf) | follow a line (Track and Line Following lab 9.2) |

## A runtime extension: the tracer

micromode is a runtime extension of reactor-uc. [src/extension/](src/extension) holds a much smaller
one, a tracer that prints what the scheduler does. The runtime calls a hook at fixed points of its
loop; each hook is a macro that stays empty unless a config header defines it. Add `TRACER=ON` to
trace any example:

```bash
make run EXAMPLE=tutorial/Blink TRACER=ON     # no modes: the tracer alone
make run EXAMPLE=tutorial/Toaster TRACER=ON   # modes: the tracer next to micromode
```

```
[trace] tag start    (1000 ms, 0)
[trace]   (1000 ms, 0) run Reactor_Toaster.reaction_1
[trace] tag complete (1000 ms, 0)
[trace] sleep until  1000 ms
[trace] tag start    (1000 ms, 1)
[trace]   (1000 ms, 1) run Reactor_Toaster.reaction_2
[trace]   (1000 ms, 1) run Reactor_Display.reaction_0
  1.000 s | TOASTING  heater on
[trace] tag complete (1000 ms, 1)
```

In the Toaster, the switch to TOASTING asked for at (1000 ms, 0) takes effect when that tag
completes, and the `reaction(reset)` of TOASTING runs one microstep later.

The runtime reads its hooks from one config header. For a program with modes, ulfc generates
`lf_extensions.h`, which wires micromode. With `TRACER=ON`,
[tracer_extensions.h](src/extension/tracer_extensions.h) replaces it: it wires the tracer and, when
micromode's headers are on the include path (the program has modes), micromode too. A hook can be
defined only once, so where both use one, micromode runs first, then the tracer.

## Notes

- A timer declared inside a mode only fires while that mode is active, but its name belongs to the
  reactor, so two timers in different modes need different names.
- A `reaction(reset)` runs when a mode is entered with a reset transition, but not when the initial
  mode becomes active at startup. The robot examples therefore start in a short `INIT` mode.
- A reaction cannot declare both `reset(X)` and `history(X)` for the same mode. Use one reaction
  per kind of transition, as in MusicBox.
