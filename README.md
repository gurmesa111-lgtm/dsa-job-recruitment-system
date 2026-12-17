# Job Recruitment and Applicant Management System (DSA Group Project)

Modular **C++17** Data Structures & Algorithms (`SWEG 3103`) group project split across 6 members, covering Chapters 1–9.

## Repository Structure

```text
include/
  models.h                  # Shared structs & enums (owned on main; do not edit on feature branches)
  <member_module>.h         # Member module headers
src/
  main.cpp                  # CLI menu & final integration
  <member_module>.cpp       # Member module implementations
tests/
  test_m<1..6>.cpp          # Standalone unit tests per member
```

## Build & Run

```powershell
# Compile full project
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o recruitment_system.exe
./recruitment_system.exe

# Compile an individual member test (example for Member 6)
g++ -std=c++17 -Wall -Wextra -Iinclude src/stack_undo_redo.cpp src/expression_eval.cpp src/status_manager.cpp tests/test_m6.cpp -o test_m6.exe
./test_m6.exe
```

## Team Branches & Ownership

| Member | Branch | Section & DSA Topics | Files Owned |
|---|---|---|---|
| **Member 1** | `feat/m1-applicant-hashing` | Applicant Registry (DLL), Hash Table (Ch. 9), Benchmark (Ch. 1) | `applicant_registry.*`, `hash_table.*`, `benchmark.*`, `main.cpp` |
| **Member 2** | `feat/m2-vacancy-trees` | Vacancy Manager (`AList`), Dept N-ary Tree & Vacancy BST (Ch. 3, 6) | `vacancy_manager.*`, `dept_tree.*`, `bst.*` |
| **Member 3** | `feat/m3-queues-circular` | Circular Intake Queue, Deque, Priority Merge/Demerge, `CSLL`/`CDLL` Ring (Ch. 3, 5) | `application_queue.*`, `priority_scheduler.*`, `circular_recruiter.*` |
| **Member 4** | `feat/m4-search-graph` | Linear/Binary/Interpolation Search & Skill Matching Graph BFS/DFS (Ch. 2, 7, 9) | `search_engine.*`, `matching_graph.*` |
| **Member 5** | `feat/m5-ranking-sorts` | Simple/Pointer Sorts, Shell, Quick, Max/Min Heap, Merge Sort (Ch. 2, 8) | `ranking_engine.*`, `simple_sorts.*`, `advanced_sorts.*` |
| **Member 6** | `feat/m6-status-stacks` | Status DLL, Two-Stack Undo/Redo, Infix-to-Postfix Evaluator (Ch. 3, 4) | `status_manager.*`, `stack_undo_redo.*`, `expression_eval.*` |

## Coding & Git Rules

1. **Never push directly to `main`** — create your own `feat/mX-...` branch from `main`, develop in your own `.h`/`.cpp` + `tests/test_mX.cpp`, and open a Pull Request.
2. **Do not modify `include/models.h`, `src/main.cpp`, or another member's files** inside your feature branch unless coordinated with the team.
3. **Manual DSA only** — implement assigned structures from scratch; do **not** replace them with `std::sort`, `std::stack`, `std::queue`, `std::deque`, `std::list`, or `std::unordered_map`.
4. **Keep functions concise (~15–40 lines)**, handle edge cases (empty/full/duplicate/null), free heap memory (`new`/`delete`), and verify clean compilation with `-Wall -Wextra`.
