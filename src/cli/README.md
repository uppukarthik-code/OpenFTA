# fta-cli — headless OpenFTA analysis

A small command-line driver that runs the OpenFTA analysis engine
without the Java/Swing GUI. It links the engine's own C sources
(`src/lib/{Appn,Analysis,PrimaryEvents,Utilities}`) against no-op stubs
for the GUI callbacks (progress bars, dialogs, canvas drawing), so the
numbers come from exactly the same code the GUI runs through JNI.

## Build

```sh
cd src/cli
make            # produces ./fta-cli ; needs only gcc and libm
```

No Java, X11, or JNI headers are required.

## Usage

```sh
fta-cli <tree.fta> [max_order] [monte_carlo_runs] [seed]
```

* `tree.fta` — an OpenFTA tree file; its first line names the `.ped`
  primary events database, resolved relative to the tree file.
* `max_order` — maximum cut set order (default 100 = effectively all).
* `monte_carlo_runs` — number of Monte Carlo simulations (0 = skip).
* `seed` — optional RNG seed for the Monte Carlo stage.

Example, from the repository root:

```sh
cd examples/bristol
../../src/cli/fta-cli bristol.fta 100 10000
```

Reports are written next to the tree file with OpenFTA's usual
suffixes and also echoed to stdout:

* `.mcs` — minimal cut sets (machine-readable, read back by the GUI)
* `.crp` — minimal cut sets report
* `.prp` — probability analysis report (exact, with cut set
  probabilities and primary event importance)
* `.mrp` — Monte Carlo simulation report

## Reproducibility

The tool is intended for scripted / CI use where analyses must be
repeatable, e.g. presenting a safety case to an independent safety
assessor:

* Minimal cut sets and probabilities are **exact** (algebraic method,
  full inclusion–exclusion expansion), so they are identical on every
  run of the same committed `.fta`/`.ped` pair.
* The Monte Carlo simulation is **deterministic by default**: the
  engine never calls `srand()`, which C defines to behave as
  `srand(1)`. Same binary + same inputs = bit-identical report. Pass a
  `seed` argument to draw a different sample deliberately.
* The only lines that differ between runs are the human-readable
  `Time :` stamps embedded in the reports; strip them (`grep -v
  '^Time'`) when diffing reports in CI.

Note: the engine's legacy sources print verbose parser traces to
stdout while loading the primary events database. The reports on disk
are unaffected; filter stdout if you script against it.
