# COMP1028-Coursework

# Document Search Engine

A menu-driven C program that indexes and searches `.txt` and `.md` files.

## Build and run on Windows

Open PowerShell in the project folder. Make sure GCC from MinGW-w64 is available.

```powershell
$sources = @(Get-ChildItem -File -Filter '*.c' -Name)
gcc -std=c17 -Wall -Wextra -Wpedantic @sources -o search_engine.exe
if ($LASTEXITCODE -eq 0) { .\search_engine.exe }
```

## Quick start

1. Select **1. Load Collection** from the main menu.
2. Select **1. Load default collection** to load the included `documents` folder.
   To use a different collection, select **2. Load from another folder**
   and enter its path.
3. Back at the main menu, select **2. Build Index**.
4. Select **4. Search**, enter a query, and choose how many results to display.

Select **3** to view statistics, **5** to open an original document by ID,
**6** to save statistics to `report.txt`, or **7** to exit.

## BBCSports dataset

Extract the BBCSports dataset before loading it. If `BBCSports` is inside the
project folder, enter `BBCSports` when prompted. If it is elsewhere, enter the
full path to the extracted folder. Build the index again after switching
collections.
