## Run
```
gcc nanosensor.c -o nanosensor -lm
./nanosensor
```
On Windows, run `nanosensor.exe` instead of `./nanosensor`.

## Sample input
- Rs = 100 ohm
- Rct before = 1000 ohm
- Rct after = 2000 ohm
- C = 1 microfarad
- Threshold = 10%

**Result:** target detected (90.9% change)
