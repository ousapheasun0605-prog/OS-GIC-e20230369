# Lab 4 — Redirection and Pipelines: Individual Report

- **Name / Student ID:** SUN Ousaphea / e20230369
- **Linux account:** gic-sun-ousaphea
- **Personal status and other word:** pass / ready

## Commands I Used

The following commands were used to select records, extract quantities, count matching records, and handle input errors.

| Stage | My command | Input received | Output produced |
|---|---|---|---|
| Select exact first field | `grep '^pass,' data/events.csv \| tee evidence/selected.txt` | Original events.csv | Three matching records: pass,2; pass,6; pass,5 |
| Extract field 2 | `grep '^pass,' data/events.csv \| cut -d, -f2 \| tee evidence/fields.txt` | Matching records from events.csv | Quantities: 2, 6, 5 |
| Count selected records | `grep '^pass,' data/events.csv \| wc -l > evidence/normal.txt` | Matching records from events.csv | Record count: 3 |
| Save stdout and stderr separately | `cat data/missing.csv > evidence/stdout.txt 2> evidence/stderr.txt` | Missing input file | Empty stdout and an error diagnostic in stderr |
| Save exit status immediately | `echo $? > evidence/status.txt` | Exit status of the preceding cat command | Nonzero exit status saved in status.txt |

## What My Tests Show

| Test | Expected | Observed | Mistake it would catch |
|---|---|---|---|
| Original records | 3 exact matches | 3 records | Incorrect matching or including pass-late |
| No match | 0 records | 0 | Incorrectly treating other statuses as matches |
| One added match plus a look-alike | 4 records | 4 records | Prefix matching or counting quantities instead of records |
| Missing input | Empty stdout, diagnostic on stderr, nonzero status | Empty stdout, missing-file diagnostic in stderr, nonzero status | Mixing output streams or failing to check the command's exit status |

## Explain the Commands

**1. Why does the comma in `grep '^WORD,'` matter?**

The comma ensures that the matching word is followed by the field separator. This means grep selects records whose first field exactly matches the requested word. For example, `grep '^pass,'` matches `pass,2` but excludes `pass-late,55`.

**2. Why does `wc -l` count records here, rather than add quantities?**

`wc -l` counts the number of lines received through the pipeline. Each matching line represents one record. It does not calculate the sum of the numerical values in the quantity column.

**3. Where did you use `>>`, and what would `>` do instead?**

I used `>>` when saving the second result in `evidence/edge.txt`. It appends the new result without removing the previous result. Using `>` instead would overwrite the file and discard the first test result.

**4. What does `tee` do that `>` alone does not?**

`tee` displays the command's standard output in the terminal while also saving the same output to a file. The `>` operator redirects output to a file without displaying it normally in the terminal.

**5. Why must `echo $?` immediately follow the command being checked?**

`$?` stores the exit status of the most recently executed command. Running another command first would replace that status, so `echo $?` must immediately follow the command being checked.

**6. Why can `cat missing-file | wc -l` report pipeline status 0?**

The pipeline normally reports the exit status of its last command. Even if `cat` fails because the input file is missing, `wc -l` can successfully count zero lines and return status 0. Therefore, the pipeline can report success even though the input operation failed.

## Limits and Evidence

These commands assume simple comma-separated text without quoted commas. The `cut` command separates fields using the specified delimiter and does not handle quoted commas as a full CSV parser would.

The saved results describe the execution performed during this lab. They do not prove that every possible input will work correctly or identify who entered the commands.

The submission includes `checkpoint.txt` and the required evidence files:

- `commands.txt`
- `selected.txt`
- `fields.txt`
- `normal.txt`
- `edge.txt`
- `stdout.txt`
- `stderr.txt`
- `status.txt`
- `checkpoint-selected.txt`

The `stdout.txt` file is intentionally empty because the missing-file diagnostic was redirected to standard error.

## Optional Work / AI Note

The Plus and Challenge exercises were optional thus weren't completed. The main Core exercises and live checkpoint were completed.

Minor AI assistance was used for understanding Linux commands,and practicing the lab concept. The live checkpoint answers were completed independently and submitted through the `oslab` helper.
