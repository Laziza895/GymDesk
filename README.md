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

![Sign up](screenshots/signup.png)

Buying a membership:

![Balance](screenshots/balance.png)

My streak and check-in:

![Streak](screenshots/streak.png)

BMI and coaches:

![Gym guide](screenshots/guide.png)

Browser version:

![Browser version](screenshots/web_streak.png)
