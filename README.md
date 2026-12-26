# Student Record Management Using File Handling

A console-based C mini project for storing student records permanently using binary file handling.

## Features
- Add a student record
- List all student records
- Search by roll number
- Update an existing record
- Delete a record
- Reject duplicate roll numbers
- Validate year (1–4) and CGPA (0–10)
- Accept names containing spaces

## Requirements
- C compiler: GCC (MinGW on Windows)
- Editor: Code::Blocks or VS Code

## Compile and Run
```bash
gcc marks_analysis.c -o marks_analysis
./marks_analysis
```
On Windows:
```bash
gcc marks_analysis.c -o marks_analysis.exe
marks_analysis.exe
```

## Data Files
- `records.dat` stores student records.
- `swap.dat` is used temporarily during deletion.

## Menu
1. Add
2. List
3. Search
4. Update
5. Delete
6. Exit

## Sample Records
| Roll | Name | Branch | Year | CGPA |
|---:|---|---|---:|---:|
| 101 | Arun Kumar | AIDS | 1 | 8.75 |
| 102 | Divya S | AIDS | 1 | 9.20 |
