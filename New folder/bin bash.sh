#!/bin/bash

echo "----- System Information -----"
echo "Date: $(date)"
echo "User: $(whoami)"
echo "System: $(uname -a)"

echo "\n----- User Input & Calculation -----"
echo "Enter two numbers:"
read a b

sum=$((a + b))
echo "Sum = $sum"

echo "\n----- String Manipulation -----"
echo "Enter a string:"
read str

echo "Length: ${#str}"
echo "Uppercase: ${str^^}"
echo "Lowercase: ${str,,}"










✅ Algorithm (Step-by-Step)
🔹 Part 1: Display System Information
Start
Display heading “System Information”
Get current date and time
Get current user name
Get system details (OS info)
Display all the above information
🔹 Part 2: User Input & Calculation
Display message “Enter two numbers”
Read two numbers from user
Perform addition:
sum = number1 + number2
Display the result (sum)
🔹 Part 3: String Manipulation
Display message “Enter a string”
Read string input from user
Find length of string
Convert string to:
Uppercase
Lowercase
Display:
Length
Uppercase string
Lowercase string
🔹 End
Stop
🎯 Viva Summary (short):
date → current date
whoami → current user
uname -a → system info
read → user input
$(( )) → arithmetic
${#str} → length
${str^^} → uppercase
${str,,} → lowercase