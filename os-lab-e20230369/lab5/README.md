# Lab 5 — Threads and Completion: Individual Report

- **Student name/ID:** [SUN Ousaphea] / e20230369
- **Ubuntu username and environment:** gic-sun-ousaphea / Shared Ubuntu server
- **My values (`oslab values lab5`):** id_a = 3, id_b = 9, steps_a = 2, steps_b = 5
- **Files:** `two_workers.c`, `evidence/normal.txt`, `evidence/changed.txt`, `evidence/checkpoint.txt`

## What I Did

| Step | My line or command | What it printed |
|---|---|---|
| The program before I added any join | `pthread_create(&ta, NULL, worker, &a)` and `pthread_create(&tb, NULL, worker, &b)` | Both workers were created, but main did not wait for their completion. |
| The join of worker A and the test of its return code | `rc = pthread_join(ta, NULL);` followed by `if (rc)` | Main waits for Worker A and checks whether the join succeeded. |
| The join of worker B and the test of its return code | `rc = pthread_join(tb, NULL);` followed by `if (rc)` | Main waits for Worker B and checks whether the join succeeded. |
| The report line, and where it is in the program | `printf("A result=%d B result=%d\n", a.result, b.result);` after both joins | `A result=6 B result=45` |
| The changed case (A 0 steps, B 1 step): my prediction and the result | Changed `a` to `{3, 0, 0}` and `b` to `{9, 1, 0}` in `changed.c` | Predicted A = 0 and B = 9. Actual result: `A result=0 B result=9`. |

## Explanation

It is safe for main to read `a.result` after joining because `pthread_join()` waits until Worker A has finished executing. Threads in the same process share an address space, so main can access the result written by the worker. The 20 ms delay is not a lock because it only pauses execution and does not prevent another thread from accessing shared data. If both workers updated one shared field, they could overwrite each other's updates due to a race condition. A mutex would be needed to protect that shared field.

## What My Tests Do Not Prove

A program producing the correct output in several runs does not prove that it is free from race conditions. Thread scheduling can change between runs, so a race condition may remain hidden even when the output looks correct.

## Plus / Challenge

Not completed.

## AI Note

AI suggested adding `pthread_join()` for both workers, checking each return code, and printing the results only after both joins. I tested the changes using `gcc -Wall -Wextra -pthread`, `timeout 5`, and `oslab check lab5`.
