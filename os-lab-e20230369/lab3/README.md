# Operating Systems — Lab 3
## Linux Files, Inodes, Hard Links, and Symbolic Links

**Student Name:** SUN Ousaphea  
**Student ID:** e20230369  
**Date:** December 2, 2026

---

## 1. Objectives

- Understand Linux wildcard expansion.
- Understand the relationship between filenames and inodes.
- Create and examine hard links and symbolic links.
- Observe how renaming and replacing files affect different link types.
- Repair a dangling symbolic link using a relative path.

## 2. Activities Completed

### Core 1 — Wildcard Expansion

Practiced wildcard patterns using `*` and `?`, and examined how quoting prevents shell wildcard expansion.

Evidence: `evidence/wildcards.txt`

### Core 2 — Hard Links and Symbolic Links

Created hard and symbolic links, renamed the original file, and observed their different behaviors.

- Hard links continued accessing the original file.
- Symbolic links became dangling when their target pathname disappeared.
- Creating a replacement file under the original name caused the symbolic link to access the replacement instead.

Evidence: `evidence/links.txt` and `evidence/replacement.txt`

### Core 3 — Symbolic Link Repair

Removed the incorrect symbolic link and recreated it using the relative target `stone-old.txt`.

Verified that the repaired link accessed the original file containing `version 876`.

### Prediction and Debrief

Submitted the prediction and saved the debrief.

## 3. Evidence Files

| File | Description |
|---|---|
| `wildcards.txt` | Wildcard expansion results |
| `links.txt` | Before rename, after rename, and repaired link states |
| `replacement.txt` | Results after creating a replacement file |

## 4. Checkpoint Status

The live checkpoint was attempted, but the first attempt was recorded as unsuccessful. A retry was not available.

Final Core milestone verification: **5/5 passed**  
Overall `oslab check lab3` result: **5/6 milestones**

## 5. Conclusion

This lab demonstrated that hard links reference the same underlying inode, while symbolic links store pathnames. Renaming a file does not break a hard link, but it can cause a symbolic link to become dangling. Reusing the original filename can make the symbolic link resolve to a different file. A relative symbolic link can be repaired to point to the intended original file.
