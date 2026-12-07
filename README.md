# GymDesk – Fitness Club Management System

A C++ console program that helps gym members stay consistent. Members check in when they visit, and members who train regularly get cashback at the end of the month.

Author: Djamilova Laziza (Creative Mind) – Individual project

## Features
- Sign up and log in (the same name can't be registered twice)
- View and edit your profile
- Buy a membership (1, 3, 6 or 12 months) from your balance
- Check in at the gym and track your visits for each week of the month
- Monthly cashback: 3+ visits every week gives 180 000 sum; 12+ visits in the month gives 120 000 sum; fewer than 12 visits and the streak is lost
- BMI calculator and coach finder based on your goal
- Book a time slot (women can also choose the FemaleFit zone)
- Data is saved in members.txt
- Invalid input (letters, out-of-range numbers) is handled without crashing

## How to compile and run
```
clang++ -std=c++17 MyProject1.cpp -o MyProject1
./MyProject1
```
On Windows: g++ -std=c++17 MyProject1.cpp -o MyProject1.exe and then MyProject1.exe.

Browser version: open gymdesk.html in any web browser. You can try it with the "Try a demo account" button.

## Screenshots
Sign up (with an invalid input):

<img width="408" height="764" alt="Screenshot 2026-12-07 at 18 06 50" src="https://github.com/user-attachments/assets/ede4c8de-de57-4fde-b2bc-75576a161d95" />

Buying a membership:

<img width="535" height="475" alt="Screenshot 2026-12-07 at 18 07 04" src="https://github.com/user-attachments/assets/d827debd-a74c-40b7-8e4c-9a0956469768" />


My streak and check-in:

<img width="533" height="404" alt="Screenshot 2026-12-07 at 18 07 22" src="https://github.com/user-attachments/assets/591c05ae-226f-4433-9941-7a474b8b663a" />


BMI and coaches:

<img width="533" height="495" alt="Screenshot 2026-12-07 at 18 08 00" src="https://github.com/user-attachments/assets/857d909f-8e14-4331-b9d7-4422913dd481" />


Browser version:

<img width="536" height="414" alt="Screenshot 2026-12-07 at 18 08 12" src="https://github.com/user-attachments/assets/eb47095d-b6e8-46d1-9163-bd8543635b45" />

