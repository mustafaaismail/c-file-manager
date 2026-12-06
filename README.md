# C File Manager

A lightweight command-line file manager written in C.

Create, delete, read, write, list, and search files directly from your terminal.

![Language: C](https://img.shields.io/badge/Language-C-blue)
![Version: v0.3.1](https://img.shields.io/badge/Version-v0.3.1-green)
![Status: In Development](https://img.shields.io/badge/Status-In%20Development-orange)

---

## Overview

**C File Manager** is a command-line application developed in C to perform basic file and directory operations.

The project uses a modular structure, separating function declarations, implementations, and application logic.

It is an ongoing learning project focused on improving C programming skills, file handling, error management, and software development practices.

The application includes a modular logging system that records file operations, errors, and application events with timestamps and log levels.

Version v0.3.0 introduced improved error handling, safer file operations, input validation, and enhanced logger reliability.

Version v0.3.1 focuses on minor code refactoring, reducing code duplication through reusable helper functions and improving maintainability.

## Features

- **File Creation** – Create new files without overwriting existing files.
- **File Deletion** – Delete existing files while preventing directory deletion.
- **File Writing** – Append content to files and create missing files when possible.
- **File Reading** – Display file contents.
- **Directory Listing** – List files and directories.
- **Keyword Search** – Search for keywords inside text files.
- **Error Codes** – Use enumerated error codes to represent operation results.
- **Modular Architecture** – Separate header and source files.
- **Logging System** – Record file operations, errors, and application events.
- **Log Levels** – Support INFO and ERROR severity levels.
- **Timestamps** – Add date and time information to each log entry.
- **Detailed Log Messages** – Include filenames, directory paths, and search keywords.
- **Input Validation** – Reject oversized input and handle empty commands.
- **Overwrite Protection** – Prevent accidental overwriting of existing files.
- **Directory Protection** – Distinguish files from directories before performing file operations.
- **Detailed Error Handling** – Identify permission, opening, reading, writing, and closing errors.
- **Unknown Command Handling** – Report and log unsupported commands.
- **Logger Error Handling** – Report logging failures without terminating the application.
- **Reusable Helper Functions** – Reduce code duplication and centralize operation reporting and permission checks.

## Project Structure

```text
c-file-manager/
│
├── include/
│   ├── error_codes.h
│   ├── file_ops.h
│   └── logger.h
│
├── src/
│   ├── main.c
│   ├── file_ops.c
│   └── logger.c
│
├── logs/
│   └── .gitkeep
│
├── .gitignore
└── README.md
```

## Requirements

- GCC compiler with C11 support
- C development environment
- Support for the `dirent.h` header

## Installation

Clone the repository:

```bash
git clone https://github.com/mustafaaismail/c-file-manager.git
cd c-file-manager
```

## Build

Compile all source files from the project root directory.

**Windows:**

```bash
gcc -Wall -Wextra src/main.c src/file_ops.c src/logger.c -o file-manager.exe
```

**Linux / macOS:**

```bash
gcc -Wall -Wextra src/main.c src/file_ops.c src/logger.c -o file-manager
```

Version v0.3.1 has been manually tested on Windows. Full cross-platform verification is planned for a future release.

## Usage

Run the application from the project root directory.

**Windows (PowerShell):**

```powershell
.\file-manager.exe
```

**Linux / macOS:**

```bash
./file-manager
```

### Available Commands

| Command | Description |
|---|---|
| `create filename` | Create a new file without overwriting an existing file |
| `delete filename` | Delete an existing file |
| `write filename content` | Append content to a file or create it if it does not exist |
| `read filename` | Display file contents |
| `list [path]` | List directory contents; defaults to the current directory |
| `search filename keyword` | Search for a keyword inside a file |
| `exit` | Exit the application |

### Example Usage

```text
file-manager> create test.txt
File created successfully

file-manager> write test.txt Hello World
Content written successfully

file-manager> create test.txt
File already exists

file-manager> read test.txt
Hello World
File read successfully

file-manager> search test.txt Hello
Found (Line 1): Hello World
Search completed successfully

file-manager> delete src
Cannot delete a directory

file-manager> list test.txt
Path is not a directory

file-manager> abc
Unknown command: abc

file-manager> delete test.txt
File deleted successfully

file-manager> exit
```

## Error Handling & Safety

The application uses enumerated error codes and standard C error-handling mechanisms to detect and report operation failures.

### File Operation Safety

- Existing files are protected against accidental overwriting.
- Directories cannot be deleted, read, written to, or searched using file-specific commands.
- Missing files and directories are detected.
- Permission errors are handled separately.
- File opening, reading, writing, and closing failures are checked.
- Directory opening, reading, and closing failures are checked.
- Open files and directories are closed before returning from error-handling paths where applicable.

### Input Validation

- Commands longer than 255 bytes are rejected.
- Remaining characters from oversized input are discarded to prevent unintended command execution.
- Empty input is ignored.
- Missing required arguments are reported.
- Unknown commands are reported and logged.
- Standard input errors are distinguished from normal end-of-input conditions.

### Error Codes

| Error Code | Description |
|---|---|
| `FS_SUCCESS` | Operation completed successfully |
| `FS_ERR_FILE_NOT_FOUND` | File or path not found |
| `FS_ERR_FILE_OPEN` | Failed to open a file |
| `FS_ERR_INVALID_INPUT` | Invalid input |
| `FS_ERR_MEMORY` | Memory-related error |
| `FS_ERR_DIR_OPEN` | Failed to open a directory |
| `FS_ERR_FILE_EXISTS` | File already exists |
| `FS_ERR_PERMISSION_DENIED` | Permission denied |
| `FS_ERR_UNKNOWN` | Unclassified error |
| `FS_ERR_IS_DIRECTORY` | The specified path is a directory |
| `FS_ERR_FILE_READ` | Failed to read a file |
| `FS_ERR_FILE_CLOSE` | Failed to close a file |
| `FS_ERR_FILE_WRITE` | Failed to write to a file |
| `FS_ERR_NOT_DIRECTORY` | The specified path is not a directory |
| `FS_ERR_DIR_READ` | Failed to read a directory |
| `FS_ERR_DIR_CLOSE` | Failed to close a directory |

Some error codes are reserved for future development.

## Code Refactoring

Version v0.3.1 introduces reusable helper functions to reduce repetitive code and improve source code organization.

### Helper Functions

| Function | Source File | Responsibility |
|---|---|---|
| `report_message()` | `main.c` | Centralize operation messages and logging |
| `report_system_error()` | `main.c` | Report and log system error descriptions |
| `report_input_error()` | `main.c` | Report and log standard input reading errors |
| `is_permission_error()` | `file_ops.c` | Identify permission-related error codes |

### Design Principles

- **DRY (Don't Repeat Yourself)** – Reduce repeated code.
- **Code Reusability** – Reuse common operations through helper functions.
- **Separation of Concerns** – Separate reporting logic from command handling.
- **Internal Linkage** – Use `static` functions to restrict internal helpers to their respective source files.
- **Maintainability** – Centralize common logic to simplify future changes.

This release focuses on internal code improvements without introducing new commands.

Further architectural improvements are planned for v0.6.0.

## Logging System

The application includes a modular logging system that records application events, file operations, and errors.

Log entries are automatically stored in:

```text
logs/system.log
```

The application must be executed from the project root directory, and the `logs/` directory must exist.

### Log Levels

| Level | Description |
|---|---|
| INFO | Successful operations and application events |
| ERROR | Failed operations, invalid commands, and input errors |

### Log Format

```text
[YYYY-MM-DD HH:MM:SS] [LEVEL] Message
```

### Example Log Output

```text
[2026-12-06 20:30:00] [INFO] Program started
[2026-12-06 20:30:05] [INFO] File created successfully: test.txt
[2026-12-06 20:30:10] [INFO] Content written successfully: test.txt
[2026-12-06 20:30:15] [ERROR] File already exists: test.txt
[2026-12-06 20:30:20] [INFO] File read successfully: test.txt
[2026-12-06 20:30:25] [INFO] Search completed successfully: 'test.txt' for keyword 'Hello'
[2026-12-06 20:30:30] [ERROR] Cannot delete a directory: src
[2026-12-06 20:30:35] [ERROR] Unknown command: abc
[2026-12-06 20:30:40] [ERROR] Input too long
[2026-12-06 20:30:45] [INFO] Directory listed successfully: .
[2026-12-06 20:30:50] [INFO] File deleted successfully: test.txt
[2026-12-06 20:30:55] [INFO] Program terminated
```

### Logger Error Handling

The logging system checks for failures during:

- Log file opening
- System time retrieval
- Local time conversion
- Time formatting
- Log file writing
- Log file closing

Logger errors are reported through the standard error stream (`stderr`).

Logging failures do not intentionally terminate the main application.

Example:

```text
Logger error: Failed to open log file
```

### Log Management

- Log entries are appended to the log file, preserving previous records.
- Each log entry includes a timestamp and severity level.
- Generated log files are excluded from version control.
- The `.gitkeep` file preserves the `logs/` directory in the repository.

## Testing

Manual testing performed during v0.3.0 and v0.3.1 includes:

- Basic file and directory operations
- Existing file overwrite protection
- Missing file and directory handling
- Invalid file and directory operations
- Oversized input rejection
- Empty input handling
- Unknown command handling
- Normal logging operations
- Application continuity when the log file cannot be opened

### Regression Testing

Manual regression testing was performed after the v0.3.1 refactoring to check that existing functionality continued to work.

Tests included:

- Successful file operations
- Common file operation errors
- Missing command arguments
- Keyword search with matching and non-matching results
- System error reporting
- Unknown command handling
- Oversized input rejection

The project was compiled using the `-Wall` and `-Wextra` compiler options.

Automated testing and additional system-level error testing are planned for future releases.

## Known Limitations

- Commands are limited to 255 bytes.
- Filenames and directory paths containing spaces are not supported.
- Keyword searches are limited to single-word input.
- Long lines may affect keyword matching and reported line numbers.
- Long log messages may be truncated by fixed-size buffers.
- Directory creation and deletion commands are not supported.
- The `logs/` directory is not created automatically.
- Full cross-platform compatibility has not yet been verified.
- Automated tests have not yet been implemented.

These limitations are planned to be addressed in future releases.

## Development Roadmap

| Version | Planned Features | Status |
|---|---|---|
| v0.1.0 | Basic file operations and keyword search | Completed |
| v0.2.0 | Logger system | Completed |
| v0.3.0 | Error handling and file operation safety | Completed |
| v0.3.1 | Minor refactoring and reusable helper functions | Completed |
| v0.4.0 | Makefile, build automation, and cross-platform improvements | Planned |
| v0.5.0 | Advanced command parsing and search | Planned |
| v0.6.0 | Code refactoring and automated testing | Planned |
| v0.7.0 | Advanced file and directory operations | Planned |
| v1.0.0 | First complete stable release | Planned |

## Contributing

This project is currently under development.

Suggestions, bug reports, and contributions are welcome.

## License

No license has been selected yet.
