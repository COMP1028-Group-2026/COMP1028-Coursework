# COMP1028-Coursework

# Document Search Engine

A menu-driven C program that builds an inverted index and returns ranked search results from a collection of documents. The program scans the selected folder and its subfolders for plain-text (`.txt`) and Markdown (`.md`) files. File extensions are case-insensitive.

## Build and run on Windows

Open PowerShell in the project folder. Make sure GCC from MinGW-w64 is available.

```powershell
$sources = @(Get-ChildItem -File -Filter '*.c' -Name)
gcc -std=c17 -Wall -Wextra -Wpedantic @sources -o search_engine.exe
if ($LASTEXITCODE -eq 0) { .\search_engine.exe }
```

## Quick start

1. Select **1. Load Collection** from the main menu.
2.Enter a project folder name such as `documents`. For a folder stored elsewhere,   enter its full path.
3. Back at the main menu, select **2. Build Index**.
4. Select **4. Search**, enter a query, and choose how many results to display.

Select **3** to view statistics, **5** to open an original document by ID,
**6** to save statistics to `report.txt`, or **7** to exit.

To switch collections, select **1. Load Collection** again and enter the new folder. Once loading succeeds, select **2. Build Index** for the new collection.

