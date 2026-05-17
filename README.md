# KronosLogParsing

A C++ log analysis and reporting system that parses Kronos InTouch device logs to detect boot activity, compute boot durations, and generate structured diagnostic reports.

The project uses regex-based event detection, Boost Date-Time processing, state tracking, and file-based report generation to analyze real-world system log data.

---

## Features

- Detects device boot start and completion events
- Parses timestamps using Boost Date-Time
- Computes boot durations automatically
- Handles incomplete and nested boot events
- Generates formatted `.rpt` diagnostic reports
- Uses regex-based log pattern matching
- Processes large log files efficiently
- Built with modern C++20

---

## How It Works

The program scans Kronos log files and searches for:

- boot start events
- boot completion events
- incomplete or overlapping boots

A state-tracking system ensures that boot events are correctly paired.

When a valid boot cycle is detected:
1. the start timestamp is recorded
2. the completion timestamp is parsed
3. the total boot duration is computed
4. a formatted report entry is generated

The implementation uses:

- `std::regex`
- Boost `ptime`
- `time_duration`
- state-based event tracking
- file stream processing

---

## Example Usage

### Input

```bash
./ps7 log1.txt
```

- `log1.txt` = Kronos InTouch log file to analyze

### Output

```txt
Device Boot Report

InTouch log file: log1.txt
Lines Scanned: 4123

=== Device boot ===
120(log1.txt): 2024-02-18 08:11:02 Boot Start
145(log1.txt): 2024-02-18 08:11:37 Boot Complete
    Boot Time: 35000ms
```

The program automatically creates:

```txt
log1.txt.rpt
```

---

## Project Structure

```txt
ps7.cpp
Makefile
README.md
```

| File | Purpose |
|---|---|
| `ps7.cpp` | Core log parsing and report generation logic |
| `Makefile` | Build automation |
| `README.md` | Project documentation |

---

## Regex Patterns

### Boot Start Detection

```regex
(\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}).*server started
```

Detects device boot initialization events and captures timestamps.

### Boot Completion Detection

```regex
(\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}).*AbstractConnector:Started SelectChannelConnector
```

Detects completed boot events and extracts completion timestamps.

---

## Algorithms & Concepts

- Log parsing
- Regular expressions
- State-machine event tracking
- File stream processing
- Timestamp parsing
- Duration computation
- Report generation
- Boost Date-Time

---

## Edge Case Handling

The parser handles:
- incomplete boot sequences
- nested boot events
- overlapping starts
- malformed log entries
- missing completion events

Incomplete boots are flagged directly in the generated report.

---

## Extra Credit Features

### Boot Summary Statistics
- total initiated boots
- completed boots
- failed/incomplete boots

### Service Tracking
The parser can additionally capture:
```txt
Starting Service...
```

entries during boot initialization.

---

## Technologies

- C++20
- Boost Date-Time
- STL
- GNU Make
- Regex processing

---

## Author

Aanya Bharti  
Computer Science & Mathematics  
University of Massachusetts Lowell
