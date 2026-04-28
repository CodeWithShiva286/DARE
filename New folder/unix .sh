#!/bin/bash

echo "----- PROCESS MANAGEMENT DEMO -----"

# 1. ps (Process Status)
echo "\nCurrent Running Processes:"
ps

# 2. fork (Creating Child Process using background)
echo "\nCreating Child Process..."
(
    echo "Child Process ID: $$"
    sleep 3
    echo "Child Process Completed"
) &

child_pid=$!

# 3. wait (Parent waits for child)
echo "Parent Process ID: $$"
echo "Waiting for Child Process..."
wait $child_pid
echo "Child Process Finished"

# 4. exec (Replacing process)
echo "\nExecuting 'ls' using exec:"
exec ls





















✅ Algorithm (Step-by-Step)
🔹 Part 1: Display Process Information
Start
Display heading “Process Management Demo”
Execute command to display running processes (ps)
Show the list of processes
🔹 Part 2: Create Child Process (fork concept)
Display message “Creating Child Process”
Create a child process (background process)
In child process:
Display Child Process ID
Perform some task (e.g., sleep for few seconds)
Display “Child Process Completed”
🔹 Part 3: Parent Waits (wait)
In parent process:
Display Parent Process ID
Wait for child process to finish (wait)
After child finishes:
Display “Child Process Finished”
🔹 Part 4: Replace Process (exec)
Execute a new command using exec
Replace current process with new program (e.g., ls)
Display output of new program
🔹 End
Stop
🎯 Viva Summary:
ps → shows running processes
fork → creates new process
wait → parent waits for child
exec → replaces current process