# Job Recruitment and Applicant Management System (C++ / DSA)

A modular **C++17** recruitment and applicant tracking system (`SWEG 3103`) implementing Data Structures and Algorithms from Chapters 1–9 without STL containers or sorting shortcuts.

## Features & DSA Modules

1. **Applicant Registry & Hashing (`applicant_registry.*`, `hash_table.*`, `benchmark.*`)**
   - Doubly Linked List for applicant CRUD and forward/backward browsing.
   - Hash Table supporting Division, Mid-Square, and Folding hash functions with Separate Chaining and Circular Linear Probing.
   - `<chrono>` empirical timing and formatted comparison tables.
2. **Job Vacancy Manager & Trees (`vacancy_manager.*`, `dept_tree.*`, `bst.*`)**
   - Dynamic array-based vacancy list.
   - Generic N-ary Company Department Tree (`firstChild` / `nextSibling`).
   - Vacancy Binary Search Tree supporting Deletion by Copying, Deletion by Merging, and Preorder, Inorder, Postorder, and Level-Order traversals.
3. **Application Queues & Recruiter Ring (`application_queue.*`, `priority_scheduler.*`, `circular_recruiter.*`)**
   - Circular Array Intake Queue, Doubly-Linked Urgent Review Deque, and Linked-List Interview Waiting Queue.
   - Priority Queue with tier-based Demerge & Merge.
   - Circular Doubly Linked List (`CDLL`) for round-robin recruiter assignment.
4. **Search Engine & Matching Graph (`search_engine.*`, `matching_graph.*`)**
   - Linear Search, Binary Search, and Interpolation Search with comparison counters.
   - `Applicant <-> Skill <-> Vacancy` Graph (Adjacency List + Adjacency Matrix) with Queue-based BFS recommendations and Stack-based DFS skill-path search.
5. **Qualification Ranking & Sorting Suite (`simple_sorts.*`, `advanced_sorts.*`, `ranking_engine.*`)**
   - Simple, Bubble, Selection, Insertion, Binary Insertion, and Pointer Sort.
   - Shell, Quick, Max-Heap / Min-Heap, stable Merge Sort, and Top-K Heap extraction.
6. **Application Status Manager & Formula Evaluator (`status_manager.*`, `stack_undo_redo.*`, `expression_eval.*`)**
   - Master Application Doubly Linked List + backward Audit Log.
   - Linked-List Two-Stack Undo/Redo (`US` & `RS`).
   - Balanced Brackets checker, Infix-to-Postfix converter, and Postfix scoring formula evaluator.

## Project Structure

```text
include/   # Shared models.h and module headers
src/       # Module implementations and integrated CLI (main.cpp)
tests/     # Standalone unit tests per module
```

## Build & Run

```powershell
g++ -std=c++17 -Wall -Wextra -Iinclude src/*.cpp -o recruitment_system.exe
./recruitment_system.exe
```
