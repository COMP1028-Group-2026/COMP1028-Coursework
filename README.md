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
2. At the folder prompt, enter the folder you want to load.
   - To load the sample documents included with the project, type `documents` and press Enter.
   - If another collection is inside the project folder, enter its folder name, such as `bbcsport`.
   - If the collection is elsewhere, enter its full path, such as `C:\Users\YourName\Downloads\bbcsport`. You can paste a          path containing spaces without quotation marks.
3. After the collection loads, select **2. Build Index**.
4. Select **4. Search**, enter a query, and choose how many results to display.

Select **3. Show Statistics** to view statistics, **5. View Document** to open an original document by ID, **6. Save Statistics Report** to save statistics to `report.txt`, or **7. Exit** to close the program.

To switch collections, select **1. Load Collection** again and enter the new folder. A successful load replaces the current collection and clears its index. Select **2. Build Index** to build an index for the new collection. If loading fails, you can continue using the previous collection and its index.

