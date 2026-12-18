# CS-210-Portfolio
SNHU CS 210 Programming Languages portfolio repository featuring my C++ project and README reflection.
# Corner Grocer Item-Tracking Program

## Overview
This C++ console application analyzes daily grocery purchase logs from `CS210_Project_Three_Input_File.txt` to help the Corner Grocer track item frequencies, generate an automatic backup file (`frequency.dat`), and display results through an interactive menu.

## Files Included
* `main.cpp` – Menu loop, input stream validation, and user interaction.
* `ItemTracker.h` / `ItemTracker.cpp` – `ItemTracker` class handling file I/O, `std::map` frequency storage, title-case normalization, and display methods.
* `CS210_Project_Three_Input_File.txt` – Sample daily purchase input log.
* `frequency.dat` – Backup output file generated automatically when the program runs.

## Reflection

### Summarize the project and what problem it was solving.
The Corner Grocer needed a way to process a plain-text log of daily produce purchases and turn it into clear, searchable insights. This C++ program reads `CS210_Project_Three_Input_File.txt` on startup into a `std::map<string, int>`, automatically writes a backup copy to `frequency.dat` without requiring user input, and provides a four-option menu to:
1. Search for the purchase frequency of an individual item.
2. Print all items and their counts in alphabetical order.
3. Display a text-based histogram of item frequencies.
4. Exit the program cleanly.

### What did you do particularly well?
I organized the application around an object-oriented design using a dedicated `ItemTracker` class split across `ItemTracker.h`, `ItemTracker.cpp`, and `main.cpp`. Keeping the data storage and file operations inside private class members protects the purchase records from unintended modification, while public methods expose clean operations for searching, listing counts, and printing the histogram. I also used a helper method to convert search queries to title case for reliable matching and added stream validation in `main.cpp` so non-numeric or out-of-range menu entries never crash the program.

### Where could you enhance your code? How would these improvements make your code more efficient, secure, and so on?
* **Performance on large datasets:** Switching from `std::map` to `std::unordered_map` would provide average $O(1)$ lookup time instead of $O(\log n)$ if the store's transaction log grew significantly (sorting only when displaying the full list or histogram).
* **Stricter file error handling:** Expanding file I/O checks to handle empty input files, malformed lines, or write permission errors for `frequency.dat` would make the program more resilient.
* **Unit testing:** Adding automated test cases for the `ItemTracker` methods and edge-case inputs would verify behavior faster during future updates.

### Which pieces of the code did you find most challenging to write, and how did you overcome this? What tools or resources are you adding to your support network?
The most challenging parts were handling C++ input stream validation cleanly when users enter non-numeric values or numbers outside 1–4, and normalizing user search strings to title case so lookups match the capitalized names stored in the map. I solved these by breaking the logic into helper methods, testing each menu path thoroughly, and relying on C++ reference documentation alongside Visual Studio debugging tools.

### What skills from this project will be particularly transferable to other projects or course work?
* Structuring object-oriented C++ programs with separate header (`.h`), implementation (`.cpp`), and driver (`main.cpp`) files.
* Using standard library associative containers (`std::map`) for real-world data aggregation and automatic sorting.
* Writing defensive user-input validation and automated file backup routines.
* Documenting and presenting a codebase clearly in a GitHub portfolio repository.

### How did you make this program maintainable, readable, and adaptable?
Separating the core tracking logic into the `ItemTracker` class keeps `main.cpp` focused purely on the user interface and menu loop. Using private members for internal data, descriptive method and variable names, and clear modular files makes it straightforward to change the input/output file names, expand the menu, or add new reporting formats later without rewriting the entire program.
