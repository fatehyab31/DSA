# Flight Management System (C++)

A console program that manages flights using three data structures:

- **BST** (`FlightBST.h`) stores all flights sorted by flight ID.
- **Max-Heap** (`RunwayQueue.h`) decides which waiting flight takes off next.
- **Graph** (`AirportGraph.h`) stores airports and routes.

## Files

| File | Purpose |
|---|---|
| `main.cpp` | Starts the program |
| `FlightSystem.h` | Menu, file loading/saving, connects everything |
| `Flight.h` | Flight data and priority score |
| `FlightBST.h` | Binary search tree of flights |
| `RunwayQueue.h` | Max-heap (takeoff queue) |
| `AirportGraph.h` | Airport network (graph) |
| `flights.txt` | Saved flights (read at start, written on exit) |

All classes are in header files, so only `main.cpp` needs to be compiled.

## Requirements

- A C++ compiler with C++11 or newer (`stoi` and `stof` need C++11).
- Keep all files in the **same folder**.

## Compile

**g++ (Linux / macOS / MinGW on Windows):**

```bash
g++ -std=c++11 main.cpp -o flight_system
```

**Visual Studio:**

1. Create a new *Empty Project* (C++).
2. Add all `.h` files and `main.cpp` to the project.
3. Press **Ctrl + F5** to build and run.

## Run

```bash
./flight_system        # Linux / macOS
flight_system.exe      # Windows
```

Run it from the folder that contains `flights.txt`. In Visual Studio, put `flights.txt` in the project folder (where the `.vcxproj` file is), or the program will print "No flights file found."

## Input file format (`flights.txt`)

One flight per line, 11 values separated by commas, with no spaces after the commas:

```
id,source,destination,airline,departure,arrival,duration,price,status,delayMinutes,score
```

Example:

```
101,LHE,KHI,PIA,08:30,10:00,1.5,25000,Scheduled,0,100
102,LHE,ISB,AirBlue,09:15,10:05,0.8,15000,Delayed,20,220
```

- `status` must be one of: `Scheduled`, `Delayed`, `Emergency`, `Departed`.
- `departure` and `arrival` use `HH:MM` (with a leading zero).
- `delayMinutes` must be 0 to 99.
- The `score` column is ignored on loading (it is recalculated), but it must be present.
- Lines with a wrong number of fields, and duplicate IDs, are skipped.

## Using the program

Type the option number and press Enter.

| No. | Option |
|---|---|
| 1 | Add flight |
| 2 | Search flight by ID |
| 3 | Cancel flight |
| 4 | Display all flights (sorted by ID) |
| 5 | Flights in an ID range |
| 6 | Count of flights per destination |
| 7 | Departure board (takeoff order) |
| 8 | Clear next flight for takeoff |
| 9 | Declare emergency |
| 10 | Report delay |
| 11 | Add route |
| 12 | Display network |
| 13 | Reachable airports (BFS) |
| 14 | Fewest-stops route |
| 15 | All possible routes (DFS) |
| 0 | Save and exit |

**Notes:**

- Enter names without spaces (for example `LHE`, not `New York`), because input is read one word at a time.
- A flight can only be added if a direct route exists between its source and destination. Otherwise a connecting route is suggested.
- Always exit with option **0**. Changes are saved only then.
- Type numbers only at the menu. A letter can make the menu repeat forever.
