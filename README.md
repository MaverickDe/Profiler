
1. macOS build & profile
2. Windows build via cross-compile (mingw-w64) & profile
3. Convert both to CSV and compare

---




# 1) Tiny project

Make a folder, then these files:

```
profiling-demo/
├─ include/
│   └─ profiler.h
├─ src/
│   ├─ main.c
│   └─ profiler.c
├─ scripts/
│   ├─ symbolize.sh
│   └─ compare.py
└─ Makefile
```


# 2) Build system (Makefile)

We’ll compile with:

* `-g` → keep debug info (names)
* `-O2` → normal speed
* `-finstrument-functions` → turn on our stopwatch hooks
* **mac only:** `-Wl,-no_pie` → makes symbolizing simple (fixed addresses)

Install tools first (one-time):

```bash
brew install llvm mingw-w64
# llvm gives you llvm-addr2line for mac symbolization
```


# 3) Run & collect raw profile (mac)

Run the mac binary; our stopwatch writes `profile.raw`:

```bash
./build/mac/app
# creates: profile.raw (in current folder)
```

What’s inside (example):

```
#addr,total_ns,calls
0x100003f20,123456789,1
0x100003c10,56789012,1
...
```

These are function **addresses** + total time (ns) + call count.

---

# 4) Symbolize → CSV (turn addresses into names)

We’ll use:

* **mac**: `llvm-addr2line`
* **windows**: `x86_64-w64-mingw32-addr2line`

### `scripts/symbolize.sh`


Use it on mac:

```bash
bash scripts/symbolize.sh build/mac/app profile.raw > profile_mac.csv
```

Now `profile_mac.csv` will look like:

```
function,total_ns,calls,addr
heavy_loop,85000000,1,0x100003c10
fib,38000000,1,0x100003f20
main,2000000,1,0x100003a90
```

---

# 5) Windows run (the cross-compiled `.exe`)

You need to **run the Windows EXE on a Windows machine/VM** (since it’s a Windows binary). Steps:

1. Copy `build/win/app.exe` to Windows
2. Run it (double-click or from `cmd`/PowerShell). It writes `profile.raw` next to it.
3. Copy back `profile.raw` to your Mac (same folder as the EXE or anywhere).

Symbolize Windows addresses on your Mac:

```bash
bash scripts/symbolize.sh build/win/app.exe path/to/windows/profile.raw > profile_win.csv
```

---

# 6) Make a tiny report (rank by percentage)

### `scripts/compare.py`


Usage:

```bash
python3 scripts/compare.py profile_mac.csv
# or compare two:
python3 scripts/compare.py profile_mac.csv profile_win.csv > compare.csv
```

`compare.csv` gives you per-function % on mac vs windows and the difference.

---

# 7) What each step means (super plain)

1. **Compile with instrumentation**
   We add `-finstrument-functions` so the compiler automatically calls our two hooks when any function starts/ends. Our hooks use a **timer**, and **log** time per function to `profile.raw`.

2. **Run the program**
   Running the binary makes it do work. The hooks measure and write raw data.

3. **Symbolize**
   The raw file has **addresses** (numbers). We use a tool to map numbers → **function names** and output **CSV** (easy to read).

4. **Report**
   We sum all time, compute **% time per function**, sort, and show “top slow functions”.

5. **Compare**
   Do the same on **Windows**. Now you have 2 CSVs. We compute percentages for each platform and compare them.
   Example: `heavy_loop = 60% on mac` vs `30% on windows` → means the performance behavior differs.

