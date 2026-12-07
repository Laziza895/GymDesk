#include<iostream>
#include<iomanip>
#include<string>
#include <fstream>
using namespace std;

void yourProfile(int i);
void checkIn(int i);
double calculateBMI(double weight, double height);
string bmiCategory(double bmi);
void editProfile(int i);
void myGymGuide(int i);
string femaleFit(int i);
void bookSession(int i);
int totalVisits(int i);
void finishWeek(int i);
void showStreak(int i);
void checkBalance(int i);
int findMember(string name);
int logIn();
int signUp();
void recommendations(int i);
void coach(int i);
void timeSlot(int i, string zone);

struct Member {
    string fullName;
    string password;
    int age;
    int streak = 0;
    string goal;
    string sportActivity;
    double height;
    double weight; 
    string gender;
    int weekVisits[4] = {0, 0, 0, 0};
    int currentWeek = 0;
    int balance = 15000000;
    string bookedSlot; 
    int cashback = 0;
    int membershipMonths = 0;
};

struct Coach {
    string fullName;
    string field;      
    int years;         
    string gender;
    int age;
};

void printCoach(Coach c);

Coach coaches[6] = {
    {"Sara Kim", "Lose weight",  6,  "Female", 29},
    {"Henry Collins",     "Lose weight",  2,  "Male",   24},
    {"Alex Morgan",    "Build muscle", 10, "Male",   38},
    {"Emily Parker", "Build muscle", 4,  "Female", 27},
    {"Lily Thompson",   "Stay fit",     5,  "Female", 30},
    {"Oliver Parker",   "Stay fit",     3,  "Male",   26}
};
int coachCount = 6;

int readInt(string prompt, int min, int max) { //important function
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= min && value <= max) {
            cin.ignore(1000, '\n');
            return value;
        }
        cout << "  Please enter a number from " << min << " to " << max << ".\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

double readDouble(string prompt, double min, double max) { 
    double value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= min && value <= max) {
            cin.ignore(1000, '\n');
            return value;
        }
        cout << "  Please enter a number from " << min << " to " << max << ".\n";
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

string toUpper(string s) {
    for (int i = 0; i < s.length(); i++) {
        s[i] = toupper(s[i]);
    }
    return s;
}

void pauseScreen() {
    cout << "\nPress Enter to go back to the menu...";
    cin.get();        
}

Member members[100];
int memberCount = 0;

Member inputMember(string name) {
    Member m;
    int choice;
    int activity;
    m.fullName = name; 
    //cout << "Enter your full name: " << endl;
    //getline(cin, m.fullName);
    m.age    = readInt("Enter your age: ", 10, 100);

   do {
        cout << "Gender (1 = male, 2 = female): ";
        cin >> choice;

        if (cin.fail()) {             
            cin.clear();              
            cin.ignore(1000, '\n');   
            choice = 0;             
    }

        if (choice != 1 && choice != 2) cout << "Invalid input, try again.\n";
    } while (choice != 1 && choice != 2);
    m.gender = (choice == 1) ? "Male" : "Female";

    
    m.weight = readDouble("Enter your weight (kg): ", 20, 300);
    m.height = readDouble("Enter your height (cm): ", 100, 250);

    do {
        cout << "\nWhat is your sport activity: \n";
        cout << "1. Beginner\n" << "2. Intermediate\n" << "3. Advanced\n";
        cout << "Choice; ";
        cin >> choice;

         if (cin.fail()) {             
        cin.clear();              
        cin.ignore(1000, '\n');   
        choice = 0;             
    }

    if (choice != 1 && choice != 2 && choice != 3) {
        cout << "Invalid input, try again.\n";
    }
    } while (choice != 1 && choice != 2 && choice != 3);
    m.sportActivity = (choice == 1) ? "Beginner" : (choice == 2) ? "Intermediate" : "Advanced";
    
    do {
        cout << "\nYour goal:\n1. Lose weight\n2. Build muscle\n3. Stay fit\nChoice: ";
        cin >> activity;
        if (cin.fail()) {            
            cin.clear();              
            cin.ignore(1000, '\n');   
            activity = 0;             
    }

        if (activity != 1 && activity != 2 && activity != 3) cout << "Invalid input, try again.\n";
    } while (activity != 1 && activity != 2 && activity != 3);
    if (activity == 1) {
        m.goal = "Lose weight"; }
    else if (activity == 2) {
        m.goal = "Build muscle"; }
    else {
        m.goal = "Stay fit"; }

    cout << "\nCreate password: ";
    cin >> m.password;

    

    return m;
}

void showMember(Member m) {
    cout << "\n------ YOUR PROFILE ------\n";
    cout << "Name:     " << m.fullName << endl;
    cout << "Age:      " << m.age << endl;
    cout << "Gender:   " << m.gender << endl;
    cout << "Weight:   " << m.weight << " kg\n";
    cout << "Height:   " << m.height << " cm\n";
    cout << "Level:    " << m.sportActivity << endl;
    cout << "Goal:     " << m.goal << endl;
    cout << "Streak:   " << m.streak << " days\n";
}
void saveData() {
    ofstream file("members.txt");
    file << memberCount << endl;            
    for (int i = 0; i < memberCount; i++) {
        file << members[i].fullName << endl;   
        file << members[i].password << endl;
        file << members[i].age << endl;
        file << members[i].gender << endl;
        file << members[i].weight << endl;
        file << members[i].height << endl;
        file << members[i].sportActivity << endl;
        file << members[i].goal << endl;
        file << members[i].streak << endl;
        for (int w = 0; w < 4; w++) file << members[i].weekVisits[w] << " ";
        file << endl;
        file << members[i].currentWeek << endl;
        file << members[i].balance << endl;
        file << members[i].cashback << endl;
        file << members[i].membershipMonths << endl;
        file << members[i].bookedSlot << endl;
    }
    file.close();
}

void loadData() {
    ifstream file("members.txt");
    if (!file) return;                
    file >> memberCount;
    file.ignore();
    for (int i = 0; i < memberCount; i++) {
        getline(file, members[i].fullName);
        getline(file, members[i].password);
        file >> members[i].age;
        file.ignore();
        getline(file, members[i].gender);
        file >> members[i].weight >> members[i].height;
        file.ignore();
        getline(file, members[i].sportActivity);
        getline(file, members[i].goal);
        file >> members[i].streak;
        file.ignore();
        for (int w = 0; w < 4; w++) file >> members[i].weekVisits[w];
        file >> members[i].currentWeek >> members[i].balance
             >> members[i].cashback >> members[i].membershipMonths;
        file.ignore();
        getline(file, members[i].bookedSlot);
    }
    file.close();
}

void mainMenu() {
    int choice;
    do {
        cout << "\n-------- MAIN MENU --------\n";
        cout << "1. Log in\n";
        cout << "2. Sign up (create account)\n";
        cout << "3. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();              
            cin.ignore(1000, '\n');   
            choice = 0;               
        } else {
            cin.ignore();             
        }

        switch (choice) {
           case 1: {
            int index = logIn();
            if (index != -1) yourProfile(index);   
            break;
        }
            case 2:
                signUp();
                break;
            case 3:
                cout << "See you, goodbye!\n";
                break;
            default:
                cout << "Invalid input. Please enter 1, 2, or 3.\n";
        }
    } while (choice != 3);
}

int findMember(string name) {
    for (int i = 0; i < memberCount; i++)
        if (members[i].fullName == name) return i;
    return -1;   
}

int logIn() {
    string name, password;
    cout << "Enter full name: ";
    getline(cin, name);
    cout << "Enter password: ";
    cin >> password;

    int i = findMember(name);
    if (i != -1 && members[i].password == password) {
        cout << "\nWelcome back, " << toUpper(members[i].fullName) << "!\n";
        return i;
    } else {
        cout << "Wrong name or password.\n";
        return -1;
    }
}

int signUp() {
    string name;
    cout << "\n------ CREATE ACCOUNT ------\n";
    cout << "Enter your full name: ";
    getline(cin, name);
    

    if (findMember(name) != -1) {
        cout << "You already have an account! Please log in instead.\n";
        return -1;  
    }

    else {
        Member m = inputMember(name);
        members[memberCount] = m;
        memberCount++;
        saveData();
        cout << "Account created!\n";
        return memberCount - 1;
    }
}

int main() {
    loadData();
    mainMenu();
    return 0;
}

// -------------------- Profile ----------------------
void yourProfile(int i) {
    int choice;
do {
    cout << "\n------ YOUR PROFILE ------\n";    
    cout << "1. View my profile\n" 
     << "2. Edit profile\n" 
     << "3. Check balance\n" 
     << "4. My streak\n" 
     << "5. My Gym Guide\n" 
     << "6. Book A Gym Session\n"
     << "0. Log out\n"; 
     choice = readInt("Choice: ", 0, 6);  

     switch (choice) {
        case 1 : showMember(members[i]); break;
        case 2 : editProfile(i); break;
        case 3 : checkBalance(i); break;
        case 4 : showStreak(i); break;
        case 5 : myGymGuide(i); break;
        case 6 : bookSession(i); break;
        case 0 : cout << "Logging out...\n"; break;
        default : cout << "Invalid input. Please enter a number from 0 to 6" << endl;
     }

        if (choice != 0) pauseScreen();

     } while (choice != 0);
     
}

// -------------------- Edit ----------------------
void editProfile(int i) {
    int choice;
    do {
        cout << "\n------ EDIT PROFILE ------\n";
        cout << "1. Age\n"
             << "2. Weight\n"
             << "3. Height\n"
             << "4. Sport activity\n"
             << "5. Goal\n"
             << "6. Password\n"
             << "0. Done\n";
        choice = readInt("Choice: ", 0, 6);

        switch (choice) {
            case 1:
                members[i].age = readInt("New age: ", 10, 100);
                break;
            case 2:
                members[i].weight = readDouble("New weight (kg): ", 20, 300);
                break;
            case 3:
                members[i].height = readDouble("New height (sm): ", 100, 250);
                break;
            case 4: {
                int a = readInt("1. Beginner\n2. Intermediate\n3. Advanced\nChoice: ", 1, 3);
                members[i].sportActivity = (a == 1) ? "Beginner" : (a == 2) ? "Intermediate" : "Advanced";
                break;
            }
            case 5: {
                int g = readInt("1. Lose weight\n2. Build muscle\n3. Stay fit\nChoice: ", 1, 3);
                members[i].goal = (g == 1) ? "Lose weight" : (g == 2) ? "Build muscle" : "Stay fit";
                break;
            }
            case 6: {
                string newPassword;
                cout << "New password: ";
                cin >> newPassword;
                cin.ignore(1000, '\n');
                members[i].password = newPassword;
                break;
            }
        }

        if (choice != 0) {
            saveData();
            cout << "Saved!\n";
        }
    } while (choice != 0);
}

// -------------------- Balance ----------------------
void checkBalance(int i) {
    int months[4] = {1, 3, 6, 12};
    int prices[4] = {1200000, 3450000, 6600000, 12000000};
    int choice;

    do {
        cout << "\n------ BALANCE ------\n";
        cout << "Your balance: " << members[i].balance << " sum\n";
        cout << "Streak bonus: " << members[i].cashback << " sum earned (already added to balance)\n";
        cout << "Membership:   ";
        if (members[i].membershipMonths == 0) cout << "none\n";
        else cout << members[i].membershipMonths << " month(s) left\n";

        cout << "\n-------- BUY MEMBERSHIP --------\n";
        cout << "   " << left << setw(12) << "Period" << setw(15) << "Price" << "Benefit" << endl;
        for (int k = 0; k < 4; k++) {
            int benefit = months[k] * prices[0] - prices[k];   // how much cheaper than paying every month
            cout << k + 1 << ". " << setw(2) << months[k] << setw(10) << " month(s)"
                 << setw(15) << to_string(prices[k]) + " sum";
            if (benefit > 0) 
            cout << benefit << " sum";
            else cout << "-";
            cout << endl;
        }
        
        cout << "0. Back\n";
        choice = readInt("Choice: ", 0, 4);

        if (choice != 0) {
            int k = choice - 1;
            if (members[i].balance >= prices[k]) {
                members[i].balance = members[i].balance - prices[k];
                members[i].membershipMonths = members[i].membershipMonths + months[k];
                saveData();
                cout << "\nMembership bought! You now have "
                     << members[i].membershipMonths << " month(s).\n";
            } else {
                cout << "/\nNot enough money. You need "
                     << prices[k] - members[i].balance << " sum more.\n";
            }
        }
    } while (choice != 0);
}

// -------------------- STREAK ----------------------
void checkIn(int i) {
    members[i].weekVisits[members[i].currentWeek]++;
    members[i].streak++;
    saveData();
    cout << "Checked in! Visits this week: "
         << members[i].weekVisits[members[i].currentWeek] << endl;
}

int totalVisits(int i) {
    int total = 0;
    for (int w = 0; w < 4; w++) {
        total = total + members[i].weekVisits[w];
    }
    return total;
}

void finishWeek(int i) {
    int w = members[i].currentWeek;
    cout << "\nWeek " << w + 1 << " finished with "
         << members[i].weekVisits[w] << " visit(s).\n";

    members[i].currentWeek++;

    if (members[i].currentWeek == 4) {         
        int total = totalVisits(i);

        bool consistent = true;
        for (int k = 0; k < 4; k++) {
            if (members[i].weekVisits[k] < 3) consistent = false;
        }

        cout << "\n---- MONTH FINISHED ----\n";
        cout << "Total visits this month: " << total << endl;

        int bonus = 0;   

        if (consistent) {
            bonus = 45000 * 4;
            cout << "3+ visits EVERY week: " << bonus << " sum!\n";
        } else if (total >= 12) {
            bonus = 30000 * 4;
            cout << "12+ visits this month: " << bonus << " sum!\n";
        }
        else {
            bonus = 0; }
        

        if (bonus > 0) {
            members[i].balance = members[i].balance + bonus;
            members[i].cashback = members[i].cashback + bonus;
            cout << bonus << " sum cashback added to your balance.\n";
        } else {
            members[i].streak = 0;
            cout << "Less than 12 visits. No cashback, and your streak is lost.\n";
        }

        if (members[i].membershipMonths > 0) {
            members[i].membershipMonths--;
            cout << "Membership months left: " << members[i].membershipMonths << endl;
        }

        for (int k = 0; k < 4; k++) members[i].weekVisits[k] = 0;
        members[i].currentWeek = 0;
    }

    saveData();
}

void showStreak(int i) {
    int total = 0;
    int choice;

    do {
        total = totalVisits(i);

        cout << "\n------ MY STREAK ------\n";
        cout << "Current streak: " << members[i].streak << " days\n\n";
        for (int w = 0; w < 4; w++) {
            cout << "Week " << w + 1 << ": " << members[i].weekVisits[w] << " visit(s)";
            if (w == members[i].currentWeek) cout << "   <- this week";
            cout << endl;
        }
        cout << "Total visits this month: " << total << " (you need 12 to keep your streak)\n";

        cout << "\nRules:\n";
        cout << " - 3+ visits in a week: 30.000 sum back\n";
        cout << " - 3+ visits every week in a row: 45.000 sum back per week\n";
        cout << " - less than 12 visits in a month: streak is lost\n";

        cout << "\n1. Check in (I am at the gym today)\n"
             << "2. Finish this week\n"
             << "0. Back\n";
        choice = readInt("Choice: ", 0, 2);

        if (choice == 1) {
            if (members[i].membershipMonths == 0) {
                cout << "You need a membership to check in. Buy one in 'Check balance'.\n";
            } else if (members[i].weekVisits[members[i].currentWeek] >= 7) {
                cout << "You already checked in 7 times this week.\n";
            } else {
                checkIn(i);
            }
        } else if (choice == 2) {
            finishWeek(i);
        }
    } while (choice != 0);
}

// -------------------- Guide ----------------------
void myGymGuide(int i) {
    int choice;
    do {
        cout << "\n------ MY GYM GUIDE ------\n";
        cout << "1. Calculate BMI\n"
             << "2. Find a coach\n"
             << "0. Back\n";
        choice = readInt("Choice: ", 0, 2);

        if (choice == 1) recommendations(i);
        else if (choice == 2) coach(i);
    } while (choice != 0);
}

double calculateBMI(double weight, double height) {  
    double heightM = height/100;       
    double bmi = weight / (heightM * heightM);
    bmi = int(bmi * 10 + 0.5) / 10.0;         
    return bmi;
}

string bmiCategory(double bmi) {
    if (bmi < 18.5) return "Underweight";
    else if (bmi < 25) return "Normal weight";
    else if (bmi < 30) return "Overweight";
    else return "Obese";
}

void recommendations(int i) {
    double bmi = calculateBMI(members[i].weight, members[i].height);
    string category = bmiCategory(bmi);

    cout << "\nYour BMI: " << bmi << endl;
    cout << "Category: " << category << endl;
    pauseScreen();
}

void coach(int i) {
    int pref = readInt("\nPreferred coach gender (1 = male, 2 = female, 3 = no preference): ", 1, 3);


    cout << "\n----- COACHES FOR YOU -----\n";
    int found = 0;
    for (int k = 0; k < coachCount; k++) {
        if (coaches[k].field != members[i].goal) continue;
        if (pref == 1 && coaches[k].gender != "Male") continue;
        if (pref == 2 && coaches[k].gender != "Female") continue;
        printCoach(coaches[k]);
        found++;
    }

    
    if (found == 0) {
        cout << "Here are all coaches for your goal:\n";
        for (int k = 0; k < coachCount; k++) {
            if (coaches[k].field == members[i].goal) printCoach(coaches[k]);
        }
    }
    pauseScreen();
}

void printCoach(Coach c) {
    cout << "\nFull name:           " << c.fullName << endl;
    cout << "Field of experience: " << c.field << endl;
    cout << "Years of experience: " << c.years << endl;
    cout << "Gender:              " << c.gender << endl;
    cout << "Age:                 " << c.age << endl;
}

// -------------------- Booking ----------------------
void bookSession(int i) {
    cout << "\n------ BOOK A GYM SESSION ------\n";

    if (members[i].membershipMonths == 0) {
        cout << "You need a membership to book a session. Buy one in 'Check balance'.\n";
        return;
    }

    cout << "Your booking: "
         << (members[i].bookedSlot == "" ? "None" : members[i].bookedSlot) << endl;

    cout << "\n1. Book a session\n"
         << "2. Cancel my booking\n"
         << "0. Back\n";
    int choice = readInt("Choice: ", 0, 2);

    if (choice == 1) {
        string zone = femaleFit(i);
        timeSlot(i, zone);
    } else if (choice == 2) {
        if (members[i].bookedSlot == "" || members[i].bookedSlot == "None") {
            cout << "You have no booking.\n";
        } else {
            members[i].bookedSlot = "None";
            saveData();
            cout << "Booking cancelled.\n";
        }
    }
}

string femaleFit(int i) {
    if (members[i].gender == "Female") {
        cout << "\nChoose zone:\n";
        cout << "1. General gym\n";
        cout << "2. FemaleFit zone (women only)\n";
        int z = readInt("Choice: ", 1, 2);
        if (z == 2) 
        return "FemaleFit zone";
    }
    
    return "General gym"; 
}


void timeSlot(int i, string zone) {
    string slots[6] = {"07:00 - 09:00", "09:00 - 11:00", "12:00 - 14:00",
                       "16:00 - 18:00", "18:00 - 20:00", "20:00 - 22:00"};
    

    cout << "\n---- TIME SLOTS (" << zone << ") ----\n";
    for (int s = 0; s < 6; s++) {
        string booking = slots[s] + " | " + zone;
        cout << s + 1 << ". " << slots[s] << " || ";
        
    }
    cout << "0. Cancel\n";
    int choice = readInt("Choice: ", 0, 6);
    if (choice == 0) return;

    string booking = slots[choice - 1] + " | " + zone;
    members[i].bookedSlot = booking;
        saveData();
        cout << "Booked: " << booking << endl;
}


 //clang++ -std=c++17 MyProject1.cpp -o MyProject1   
 //./MyProject1

