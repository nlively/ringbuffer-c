# C Ring Buffer Challenge

## Problem

Write a ring buffer for integers with these operations:

* init(buffer*, capacity)
* push(buffer*, int value) → returns error if full
* pop(buffer*, int* out) → returns error if empty
* is_empty(buffer*)
* is_full(buffer*)

## Constraints

* use a raw array (`malloc` or static)
* no resizing
* O(1) for all operations
* no STL / external libs

## Requirements / Edge Cases

* correct wraparound (`head` and `tail` loop back to 0)
* distinguish full vs empty correctly
* do not overwrite unread data
* no memory leaks

## Test Cases
* push until full -> verify rejection on extra push
* pop until empty -> verify rejection on extra pop
* interleave push/pop to force wraparound:

```
push 1,2,3
pop -> 1
push 4
pop -> 2,3,4 (in order)
```

## Optional Hard Mode
* remove `size` and rely on `head` / `tail` (classic ambiguity problem)
* make it generic with `void*` + element size
* add a lock-free version using atomics