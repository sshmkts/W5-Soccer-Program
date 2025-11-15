// Weekly Performance Evaluator - Week 5

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
using namespace std;

// Constants 
const double PRO_TRAIN_HRS = 6.0;
const double INT_TRAIN_HRS = 3.0;
const double SLEEP_MIN_OK = 7.0;
const double SLEEP_GOOD_MIN = 7.5;
const double SLEEP_GOOD_MAX = 9.0;
const double W_TRAIN = 10.0;
const double W_SLEEP = 5.0;

const int INPUT_FLUSH = 10000;
const int SESSIONS_PER_WK = 3;
const double SHIFT_MIN = 10.0;

// constants to avoid magic numbers
const int MIN_AGE = 1;
const double MIN_TRAINING_HOURS = 0.0;
const double MIN_SLEEP_HOURS = 0.01;

const int MENU_MIN_CHOICE = 0;
const int MENU_MAX_CHOICE = 3;

const double PRO_TECH_MINS = 50.0;
const double PRO_COND_MINS = 30.0;
const double INT_TECH_MINS = 45.0;
const double INT_COND_MINS = 25.0;
const double BEG_TECH_MINS = 35.0;
const double BEG_COND_MINS = 20.0;

const int REST_DAYS_HIGH = 2;
const int REST_DAYS_MODERATE = 1;
const int REST_DAYS_LOW = 0;

// Function Prototypes 
void setConsoleColor();
void showBanner();

int getValidInt(const string& prompt, int minValue);
double getValidDouble(const string& prompt, double minValue);

void collectPlayerData(string& player, int& age,
    double& trainingHours, double& sleepHours);

void evaluateLevel(double trainingHours, double sleepHours,
    string& level, double& readinessScore, string& advice);

int getMenuChoice(); // Menu option input

void handleLevelReport(const string& player, int age,
    double trainingHours, double sleepHours,
    const string& level, double readinessScore,
    const string& advice);

void handleTrainingPlanReport(const string& player, int age,
    const string& level, double sleepHours);

void handleRecoveryReport(const string& player, int age,
    double trainingHours, double sleepHours);

// FUNCTIONS 

// color
void setConsoleColor()
{
    system("color 1E");
}

// Banner
void showBanner()
{
    cout << "===================================\n";
    cout << "    Weekly Performance Evaluator\n";
    cout << "===================================\n\n";
}

// Basic int 
int getValidInt(const string& prompt, int minValue)
{
    int value;
    cout << prompt;
    while (!(cin >> value) || value < minValue) {
        cin.clear();
        cin.ignore(INPUT_FLUSH, '\n');
        cout << "Invalid input. " << prompt;
    }
    cin.ignore(INPUT_FLUSH, '\n');
    return value;
}

// Basic double 
double getValidDouble(const string& prompt, double minValue)
{
    double value;
    cout << prompt;
    while (!(cin >> value) || value < minValue) {
        cin.clear();
        cin.ignore(INPUT_FLUSH, '\n');
        cout << "Invalid input. " << prompt;
    }
    cin.ignore(INPUT_FLUSH, '\n');
    return value;
}

// Collecting all user inputs
void collectPlayerData(string& player, int& age,
    double& trainingHours, double& sleepHours)
{
    cout << "Enter player's full name: ";
    getline(cin, player);

    age = getValidInt("Enter player's age: ", MIN_AGE);

    cout << fixed << showpoint << setprecision(2);

    trainingHours = getValidDouble("Training hours this week: ", MIN_TRAINING_HOURS);
    sleepHours = getValidDouble("Avg sleep hours per night: ", MIN_SLEEP_HOURS);
}

// Level + readiness calculations
void evaluateLevel(double trainingHours, double sleepHours,
    string& level, double& readinessScore, string& advice)
{
    readinessScore = (trainingHours * W_TRAIN)
        + ((sleepHours - SLEEP_MIN_OK) * W_SLEEP);

    if (trainingHours >= PRO_TRAIN_HRS &&
        (sleepHours >= SLEEP_GOOD_MIN && sleepHours <= SLEEP_GOOD_MAX))
        level = "Pro";
    else if (trainingHours >= INT_TRAIN_HRS && sleepHours >= SLEEP_MIN_OK)
        level = "Intermediate";
    else
        level = "Beginner";

    if (sleepHours < SLEEP_MIN_OK || trainingHours < INT_TRAIN_HRS)
        advice = "Build base: 3 sessions + 8h sleep.";
    else if (trainingHours >= PRO_TRAIN_HRS &&
        !(sleepHours >= SLEEP_GOOD_MIN && sleepHours <= SLEEP_GOOD_MAX))
        advice = "Improve sleep routine.";
    else
        advice = "Good balance.";
}

// Menu choice
int getMenuChoice()
{
    int choice;
    cout << "\nMenu:\n";
    cout << "  1) Evaluate Level\n";
    cout << "  2) Training Plan\n";
    cout << "  3) Recovery\n";
    cout << "  0) Quit\n";
    cout << "Enter choice: ";

    // Last week: lost points for magic numbers here (0 and 3). Now using MENU_MIN_CHOICE and MENU_MAX_CHOICE.
    while (!(cin >> choice) || choice < MENU_MIN_CHOICE || choice > MENU_MAX_CHOICE) {
        cin.clear();
        cin.ignore(INPUT_FLUSH, '\n');
        cout << "Invalid. Enter " << MENU_MIN_CHOICE << "-" << MENU_MAX_CHOICE << ": ";
    }

    cin.ignore(INPUT_FLUSH, '\n');
    return choice;
}

// REPORT: LEVEL 
void handleLevelReport(const string& player, int age,
    double trainingHours, double sleepHours,
    const string& level, double readinessScore,
    const string& advice)
{
    cout << "\n----- LEVEL -----\n";
    cout << "Player: " << player << "\n";
    cout << "Age   : " << age << "\n";
    cout << "Level : " << level << "\n";
    cout << "Readiness Score: " << readinessScore << "\n";

    ofstream out("report.txt");
    if (out) {
        out << "WEEKLY PERFORMANCE REPORT (Week 5)\n";
        out << "Section: LEVEL\n";
        out << "----------------------------------\n";
        out << left << setw(18) << "Player:" << right << setw(20) << player << "\n";
        out << left << setw(18) << "Age:" << right << setw(20) << age << "\n";
        out << left << setw(18) << "Training:" << right << setw(20) << trainingHours << "\n";
        out << left << setw(18) << "Sleep:" << right << setw(20) << sleepHours << "\n";
        out << left << setw(18) << "Level:" << right << setw(20) << level << "\n";
        out << left << setw(18) << "Readiness:" << right << setw(20) << readinessScore << "\n";
        out << left << setw(18) << "Advice:" << right << setw(20) << advice << "\n";
        out.close();
    }
}

// REPORT: TRAINING PLAN 
void handleTrainingPlanReport(const string& player, int age,
    const string& level, double sleepHours)
{
    string planFocus;
    double techMins;
    double condMins;

    // Main plan logic
    if (level == "Pro") {
        techMins = PRO_TECH_MINS;
        condMins = PRO_COND_MINS;
        planFocus = "High Tempo";
    }
    else if (level == "Intermediate") {
        techMins = INT_TECH_MINS;
        condMins = INT_COND_MINS;
        planFocus = "Basics";
    }
    else {
        techMins = BEG_TECH_MINS;
        condMins = BEG_COND_MINS;
        planFocus = "Ball Mastery";
    }

    // Adjust for low sleep
    if (sleepHours < SLEEP_MIN_OK && condMins >= SHIFT_MIN) {
        techMins += SHIFT_MIN;
        condMins -= SHIFT_MIN;
    }

    cout << "\n------- TRAINING PLAN -------\n";
    cout << left << setw(18) << "Player:" << right << setw(20) << player << "\n";
    cout << left << setw(18) << "Level:" << right << setw(20) << level << "\n";
    cout << left << setw(18) << "Focus:" << right << setw(20) << planFocus << "\n";

    double totalTech = 0;
    double totalCond = 0;

    for (int s = 1; s <= SESSIONS_PER_WK; s++) {
        cout << left << setw(10) << s
            << setw(15) << techMins
            << setw(15) << condMins << "\n";
        totalTech += techMins;
        totalCond += condMins;
    }

    ofstream out("report.txt");
    if (out) {
        out << "WEEKLY PERFORMANCE REPORT (Week 5)\n";
        out << "Section: TRAINING PLAN\n";
        out << "----------------------------------\n";
        out << left << setw(18) << "Player:" << right << setw(20) << player << "\n";
        out << left << setw(18) << "Tech total:" << right << setw(20) << totalTech << "\n";
        out << left << setw(18) << "Cond total:" << right << setw(20) << totalCond << "\n";
        out.close();
    }
}

// REPORT: RECOVERY
void handleRecoveryReport(const string& player, int age,
    double trainingHours, double sleepHours)
{
    string fatigue = "Low";
    int rest = REST_DAYS_LOW;
    string tip;

    // Fatigue 
    if (sleepHours < SLEEP_MIN_OK)
        fatigue = "High";
    else if (trainingHours >= PRO_TRAIN_HRS ||
        trainingHours < INT_TRAIN_HRS)
        fatigue = "Moderate";

    if (fatigue == "High")
        rest = REST_DAYS_HIGH;
    else if (fatigue == "Moderate")
        rest = REST_DAYS_MODERATE;

    // Simple tips
    if (sleepHours < SLEEP_MIN_OK) tip = "Aim for 8h sleep.";
    else if (trainingHours >= PRO_TRAIN_HRS) tip = "Foam roll.";
    else tip = "Light stretching.";

    cout << "\n---- RECOVERY ----\n";
    cout << left << setw(18) << "Fatigue:" << right << setw(20) << fatigue << "\n";
    cout << left << setw(18) << "Rest Days:" << right << setw(20) << rest << "\n";
    cout << left << setw(18) << "Tip:" << right << setw(20) << tip << "\n";

    ofstream out("report.txt");
    if (out) {
        out << "WEEKLY PERFORMANCE REPORT (Week 5)\n";
        out << "Section: RECOVERY\n";
        out << "----------------------------------\n";
        out << left << setw(18) << "Fatigue:" << right << setw(20) << fatigue << "\n";
        out << left << setw(18) << "Rest Days:" << right << setw(20) << rest << "\n";
        out << left << setw(18) << "Tip:" << right << setw(20) << tip << "\n";
        out.close();
    }
}

//  MAIN //
int main()
{
    setConsoleColor();
    showBanner();

    string player;
    int age;
    double trainingHours;
    double sleepHours;

    collectPlayerData(player, age, trainingHours, sleepHours);

    string level;
    double readinessScore;
    string advice;

    evaluateLevel(trainingHours, sleepHours, level, readinessScore, advice);

    // Menu loop
    int choice;
    do {
        choice = getMenuChoice();

        switch (choice)
        {
        case 1:
            handleLevelReport(player, age, trainingHours, sleepHours,
                level, readinessScore, advice);
            break;

        case 2:
            handleTrainingPlanReport(player, age, level, sleepHours);
            break;

        case 3:
            handleRecoveryReport(player, age, trainingHours, sleepHours);
            break;

        case 0:
            cout << "\nExiting...\n";
            break;
        }

    } while (choice != 0);

    return 0;
}
