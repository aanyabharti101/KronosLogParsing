# PS7: Kronos Log Parsing

## Contact
Name: Aanya Bharti
Section: 203
Time to Complete: 5-7 hours


## Description
Explain what the project does.
This program parses Kronos InTouch log files to detect device boot activity.
It identifies boot start and completion events, computes boot durations using Boost Date-Time,
and outputs a structured `.rpt` report.

### Features
Describe what your major decisions were and why you did things that way.
- Detects boot start and end events using regex
  - Regex is used because log files contain structured but not perfectly uniform text, so pattern matching is more flexible than manual parsing
  - The start pattern specifically looks for `(log.c.NUMBER) server started` to avoid matching unrelated “started” lines

- Computes boot duration using Boost `ptime`
  - Boost Date-Time is used instead of manual parsing to ensure accurate time calculations
  - This avoids errors with time differences and simplifies the implementation

- Handles incomplete/nested boots as failures
  - A `bootActive` flag ensures that each start is properly paired with an end
  - If another start appears before an end, the previous boot is considered incomplete
  - This prevents overlapping or incorrect boot pairings

- Outputs formatted report with:
  - Boot start/end lines
  - Duration
  - Total line count
  - The formatting is designed to match the expected autograder output exactly, including spacing and structure




### Approach
Describe your overall approach to solving this problem.
The program reads the log twice:

1. First pass counts total lines
   - This allows the program to include "Lines Scanned" in the header without storing the entire file in memory

2. Second pass parses events
   - Each line is checked against regex patterns for start and end events
   - This keeps parsing simple and efficient

A `bootActive` flag is used to track whether a boot is in progress.
- If a new start appears before an end → previous boot is marked failed
  - This prevents counting multiple overlapping boots incorrectly
- If an end appears → duration is computed and boot is completed
  - The start and end timestamps are converted to `ptime` and subtracted to get duration
- If the file ends while a boot is active → it is marked as incomplete

This state-based approach ensures correct pairing of events and avoids mismatched logs.



### Regex
What regular expressions did you use?  Explain what each one does.

Start Regex
^(\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}): \(log\.c\.\d+\) server started
This regex detects boot start events. It matches a timestamp at the beginning of the line and ensures the line contains (log.c.NUMBER) server started, which identifies a valid boot start. The timestamp is captured so it can be used later for duration calculations.

End Regex
^(\d{4}-\d{2}-\d{2} \d{2}:\d{2}:\d{2}).*AbstractConnector:Started SelectChannelConnector
This regex detects when a boot has completed. It captures the timestamp and matches the part of the log indicating that the system has finished initializing. The captured timestamp is used to compute how long the boot took.

Service Regex (Extra Credit)
Starting Service\.\s+(.*)
This regex matches lines where services are starting during the boot process. It captures the service name after "Starting Service.", which allows the program to list all services that were initialized.


### Issues
- The most difficult part of this project was designing the regex patterns.  
- When the regex was too broad, it matched too many lines (especially in log3), which caused incorrect boot counts  
- When it was too strict, it failed to match valid lines  

- Another challenge was matching the exact output format expected by the autograder.  
- Small differences in spacing, wording, or line breaks caused tests to fail even when the logic was mostly correct  

- Handling nested or incomplete boots was also tricky.  
- Without careful use of the `bootActive` flag, multiple start lines could lead to incorrect pairing of events  

- What I learned:
- Log parsing requires both correct pattern matching and careful state tracking  
- Regex needs to be precise but not overly restrictive  
- Output formatting is just as important as logic when working with autograders  

- What does not fully work:
- My program still struggles with some edge cases in log3, where extra “server started” lines may still be incorrectly counted  
- This affects the total number of detected boots in that file  



### Extra Credit
Anything special you did.  This is required to earn bonus points.
- 1. **Summary header showing total, successful, and failed boots**
- Implemented using counters for initiated and completed boots  
- The summary is printed at the end of the report  

- 2. **Service tracking by capturing all "Starting Service" lines**
- Implemented using a regex to extract service names  
- The program records and outputs the services started during the boot process  

- Note:
- While both features are implemented, the summary header formatting does not exactly match the autograder’s expected format


## Acknowledgements
List all sources of help including the instructor or TAs, classmates, and web pages.
- Course instructor and assignment description
- Discord and class discussions
- Boost Date-Time documentation
- C++ regex documentation

