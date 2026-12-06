// Name:        Youssef Safeh
// Course:      ITCS 2530 - C++ Programming
//Assignment:  Week 07 Programming Assignment
// Program:     Leftover Rescue Planner
// Description: Asks about the user's cooking habits, checks every answer for
//              invalid input, and estimates how much money is lost to wasted
//              food each week, month, and year. The results are shown in a
//              formatted table, and the same report is saved to report.txt.
//              Week 03 adds selection statements: an if / else if / else chain
//              rates the user's waste level, and a switch menu lets the user
//              run a spoilage check or plan a savings goal.
//              Week 04 adds repetition: while loops keep asking until each
//              answer is valid, a for loop prints a 4-week running total table,
//              and a do-while loop repeats the menu until the user picks Exit.
//              Week 06 adds enum, functions, and an array to store four
//              weeks of food waste amounts and calculate the total and average.

#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <windows.h>

using namespace std;

// ===================== Week 06: Enum =====================
enum WasteLevel
{
    LOW,
    MODERATE,
    HIGH
};


// ===================== Week 07: Structure =====================
struct FoodWasteSession
{
    int weekNumber;
    double moneyWasted;
    double groceryBudget;
    int wastePercentage;
};


// ===================== Week 06: Function Prototypes =====================
void displayBanner(int tableWidth);
void setConsoleColor(int colorCode);

void collectInput(string& favoriteDish,
    string& spoiledIngredient,
    double& weeklyGroceryBudget,
    int& wastePercent);

double validateDoubleInput(string prompt, double minimum, double maximum);
int validateIntegerInput(string prompt, int minimum, int maximum);

bool isValidWasteAmount(double amount, double minimum, double maximum);

void fillWasteAmounts(double weeklyWasteAmounts[], int numberOfWeeks,
    double minimum, double maximum);

double calculateTotalWaste(const double weeklyWasteAmounts[], int numberOfWeeks);
double calculateAverageWaste(const double weeklyWasteAmounts[], int numberOfWeeks);



void fillFoodWasteSessions(FoodWasteSession sessions[],
    const double weeklyWasteAmounts[], int numberOfWeeks,
    double weeklyGroceryBudget, int wastePercent);

void displayFoodWasteSessions(ostream& output,
    const FoodWasteSession sessions[], int numberOfWeeks);


void calculateWaste(double weeklyGroceryBudget, int wastePercent,
    double& weeklyWasteCost, double& monthlyWasteCost,
    double& yearlyWasteCost, double& monthlyGroceryCost,
    double& yearlyGroceryCost, double& weeklySavings,
    double& monthlySavings, double& yearlySavings);

WasteLevel determineWasteLevel(int wastePercent, double weeklyWasteCost,
    int lowWastePercent, int highWastePercent, double highWeeklyWaste);

string getWasteAdvice(WasteLevel wasteLevel);

void displayReport(ostream& output, int labelWidth, int moneyWidth,
    int tableWidth, int numberOfWeeks, int projectionWeeks,
    double weeklyGroceryBudget, double monthlyGroceryCost,
    double yearlyGroceryCost, double weeklyWasteCost,
    double monthlyWasteCost, double yearlyWasteCost,
    double weeklySavings, double monthlySavings, double yearlySavings,
    const string& favoriteDish, const string& spoiledIngredient,
    int wastePercent, WasteLevel wasteLevel, const string& wasteAdvice,
    const double weeklyWasteAmounts[], double totalArrayWaste,
    double averageArrayWaste, const FoodWasteSession sessions[]);

void saveReport(int labelWidth, int moneyWidth, int tableWidth,
    int numberOfWeeks, int projectionWeeks,
    double weeklyGroceryBudget, double monthlyGroceryCost,
    double yearlyGroceryCost, double weeklyWasteCost,
    double monthlyWasteCost, double yearlyWasteCost,
    double weeklySavings, double monthlySavings, double yearlySavings,
    const string& favoriteDish, const string& spoiledIngredient,
    int wastePercent, WasteLevel wasteLevel, const string& wasteAdvice,
    const double weeklyWasteAmounts[], double totalArrayWaste,
    double averageArrayWaste, const FoodWasteSession sessions[]);

int displayMenu(int exitChoice);

void runSpoilageChecker(const string& spoiledIngredient,
    const string& favoriteDish, int maxDaysLeft, int useSoonDays);

void planSavingsGoal(double weeklySavings, int weeksPerYear,
    double minimumGoalCost, double maximumGoalCost);



int main()
{
    // ===================== Named constants =====================
    const int WEEKS_PER_YEAR = 52;
    const int MONTHS_PER_YEAR = 12;
    const double WASTE_CUT_FRACTION = 0.50;     // "what if I cut my waste in half?"

    // Limits that decide whether a number answer is valid
    const double MIN_WEEKLY_BUDGET = 1.00;
    const double MAX_WEEKLY_BUDGET = 2000.00;   // anything bigger is most likely a typo
    const int MIN_WASTE_PERCENT = 0;
    const int MAX_WASTE_PERCENT = 100;
    const int IGNORE_LIMIT = 1000;              // max characters to skip when clearing a bad line

    // Week 03: cutoffs used by the waste level rating
    const int LOW_WASTE_PERCENT = 10;           // tossing 10% or less counts as low
    const int HIGH_WASTE_PERCENT = 25;          // tossing 25% or more counts as high
    const double HIGH_WEEKLY_WASTE = 25.00;     // $25+ tossed per week is high, even at a small %

    // Week 03: limits for the answers asked inside the menu
    const int MAX_DAYS_LEFT = 60;               // spoilage check accepts 0 to 60 days
    const int USE_SOON_DAYS = 2;                // 1 or 2 days left means "use it right away"
    const double MIN_GOAL_COST = 1.00;
    const double MAX_GOAL_COST = 10000.00;

    // Week 04: the for loop prints one row per week for this many weeks
    const int PROJECTION_WEEKS = 4;
    const int EXIT_CHOICE = 3;                  // menu number that ends the do-while loop


    // Week 06: array settings
    const int NUMBER_OF_WEEKS = 4;
    const double MIN_WASTE_AMOUNT = 0.00;
    const double MAX_WASTE_AMOUNT = 2000.00;




    // Report layout: one label column plus three money columns
    const int LABEL_WIDTH = 28;
    const int MONEY_WIDTH = 12;
    const int TABLE_WIDTH = LABEL_WIDTH + 3 * MONEY_WIDTH;

    // ===================== Variables =====================
    // The user's answers (numbers start at 0)
    string favoriteDish;
    string spoiledIngredient;
    double weeklyGroceryBudget = 0.0;
    int wastePercent = 0;

    double weeklyWasteCost = 0.0;
    double monthlyWasteCost = 0.0;
    double yearlyWasteCost = 0.0;

    double monthlyGroceryCost = 0.0;
    double yearlyGroceryCost = 0.0;

    double weeklySavings = 0.0;
    double monthlySavings = 0.0;
    double yearlySavings = 0.0;

    WasteLevel wasteLevel;
    string wasteAdvice;

    int menuChoice = 0;

    double weeklyWasteAmounts[NUMBER_OF_WEEKS] = { 0.0 };

    // Week 07: local array of structures
    FoodWasteSession weeklySessions[NUMBER_OF_WEEKS];
    double totalArrayWaste = 0.0;
    double averageArrayWaste = 0.0;

    // Display money with two decimal places.

    cout << fixed << setprecision(2);
    


    // ===================== Welcome Banner =====================

    setConsoleColor(11);
    displayBanner(TABLE_WIDTH);
    setConsoleColor(7);

    // ===================== Collect User Input =====================

    collectInput(favoriteDish, spoiledIngredient,
        weeklyGroceryBudget, wastePercent);

    // ===================== Week 06: Calculations =====================

    calculateWaste(weeklyGroceryBudget, wastePercent,
        weeklyWasteCost, monthlyWasteCost, yearlyWasteCost,
        monthlyGroceryCost, yearlyGroceryCost,
        weeklySavings, monthlySavings, yearlySavings);

    // ===================== Determine Waste Level =====================

    wasteLevel = determineWasteLevel(wastePercent, weeklyWasteCost,
        LOW_WASTE_PERCENT, HIGH_WASTE_PERCENT, HIGH_WEEKLY_WASTE);

    wasteAdvice = getWasteAdvice(wasteLevel);

    // ===================== Week 06: Collect Array Values =====================

    cout << "\nFOUR-WEEK FOOD WASTE TRACKER\n";
    cout << "Enter how much money you threw away in each week.\n\n";

    fillWasteAmounts(weeklyWasteAmounts, NUMBER_OF_WEEKS,
        MIN_WASTE_AMOUNT, MAX_WASTE_AMOUNT);

    // Calculate the array total and average.

    totalArrayWaste = calculateTotalWaste(
        weeklyWasteAmounts, NUMBER_OF_WEEKS);

    averageArrayWaste = calculateAverageWaste(
        weeklyWasteAmounts, NUMBER_OF_WEEKS);

    // ===================== Week 07: Fill Struct Array =====================
    fillFoodWasteSessions(weeklySessions, weeklyWasteAmounts,
        NUMBER_OF_WEEKS, weeklyGroceryBudget, wastePercent);


    // ===================== Display Report =====================

    displayReport(cout, LABEL_WIDTH, MONEY_WIDTH, TABLE_WIDTH,
        NUMBER_OF_WEEKS, PROJECTION_WEEKS,
        weeklyGroceryBudget, monthlyGroceryCost, yearlyGroceryCost,
        weeklyWasteCost, monthlyWasteCost, yearlyWasteCost,
        weeklySavings, monthlySavings, yearlySavings,
        favoriteDish, spoiledIngredient, wastePercent,
        wasteLevel, wasteAdvice, weeklyWasteAmounts,
        totalArrayWaste, averageArrayWaste, weeklySessions);

    // ===================== Save Report =====================

    saveReport(LABEL_WIDTH, MONEY_WIDTH, TABLE_WIDTH,
        NUMBER_OF_WEEKS, PROJECTION_WEEKS,
        weeklyGroceryBudget, monthlyGroceryCost, yearlyGroceryCost,
        weeklyWasteCost, monthlyWasteCost, yearlyWasteCost,
        weeklySavings, monthlySavings, yearlySavings,
        favoriteDish, spoiledIngredient, wastePercent,
        wasteLevel, wasteAdvice, weeklyWasteAmounts,
        totalArrayWaste, averageArrayWaste, weeklySessions);

    setConsoleColor(10);
    cout << "\nYour report was also saved to report.txt\n";
    setConsoleColor(7);

    // ===================== Week 03/04: Options Menu =====================

    do
    {
        menuChoice = displayMenu(EXIT_CHOICE);

        switch (menuChoice)
        {
        case 1:

            runSpoilageChecker(spoiledIngredient,
                favoriteDish, MAX_DAYS_LEFT, USE_SOON_DAYS);

            break;

        case 2:

            planSavingsGoal(weeklySavings, WEEKS_PER_YEAR,
                MIN_GOAL_COST, MAX_GOAL_COST);

            break;

        case EXIT_CHOICE:

            cout << "\nNo problem - your report is saved in report.txt.\n";

            break;

        default:

            cout << "\nThat isn't a menu choice. Please try again.\n";

            break;
        }

    } while (menuChoice != EXIT_CHOICE);

    setConsoleColor(11);

    cout << "\nThanks for using the Leftover Rescue Planner!\n";
    cout << "Hope you find great savings.\n";

    setConsoleColor(7);

    return 0;
}


// ===================== Week 06: Function Definitions =====================


// Displays the welcome banner.

void displayBanner(int tableWidth)
{
    cout << setfill('=') << setw(tableWidth) << "" << setfill(' ') << '\n';

    cout << "             WELCOME TO THE LEFTOVER RESCUE PLANNER\n";
    cout << "        Find out what wasted food is really costing you,\n";
    cout << "      and how much you could save by using it up in time.\n";

    cout << setfill('=') << setw(tableWidth) << "" << setfill(' ') << '\n';

    cout << "Answer 4 quick questions to get your personal food waste report.\n\n";
}


// Changes the console text color.

void setConsoleColor(int colorCode)
{
    HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);

    SetConsoleTextAttribute(console, colorCode);
}


// Collects the user's answers.

void collectInput(string& favoriteDish,
    string& spoiledIngredient,
    double& weeklyGroceryBudget,
    int& wastePercent)
{
    cout << "What is your favorite dish to cook? ";

    getline(cin, favoriteDish);

    // Validate that the dish name is not empty.

    while (favoriteDish == "")
    {
        cout << "Please type the name of a dish: ";
        getline(cin, favoriteDish);
    }

    cout << "Which ingredient usually spoils before you use it? ";

    getline(cin, spoiledIngredient);

    // Validate that the ingredient name is not empty.

    while (spoiledIngredient == "")
    {
        cout << "Please type the name of an ingredient: ";
        getline(cin, spoiledIngredient);
    }

    weeklyGroceryBudget = validateDoubleInput(
        "How much do you spend on groceries each week? $",
        1.00, 2000.00);

    wastePercent = validateIntegerInput(
        "About what percent of your groceries get thrown out (0-100)? ",
        0, 100);
}


// Validates a decimal number.

double validateDoubleInput(string prompt, double minimum, double maximum)
{
    double number = 0.0;

    cout << prompt;
    cin >> number;

    while (!cin || cin.peek() != '\n'
        || number < minimum || number > maximum)
    {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Invalid input. Enter a number from $"
            << minimum << " to $" << maximum << ": ";

        cin >> number;
    }

    cin.ignore(1000, '\n');

    return number;
}


// Validates a whole number.

int validateIntegerInput(string prompt, int minimum, int maximum)
{
    int number = 0;

    cout << prompt;
    cin >> number;

    while (!cin || cin.peek() != '\n'
        || number < minimum || number > maximum)
    {
        cin.clear();
        cin.ignore(1000, '\n');

        cout << "Invalid input. Enter a whole number from "
            << minimum << " to " << maximum << ": ";

        cin >> number;
    }

    cin.ignore(1000, '\n');

    return number;
}


// Checks whether a weekly waste amount is within the allowed range.

bool isValidWasteAmount(double amount, double minimum, double maximum)
{
    return amount >= minimum && amount <= maximum;
}


// Collects and validates the four array values.

void fillWasteAmounts(double weeklyWasteAmounts[], int numberOfWeeks,
    double minimum, double maximum)
{
    for (int i = 0; i < numberOfWeeks; i++)
    {
        cout << "Enter food waste amount for Week "
            << i + 1 << ": $";

        cin >> weeklyWasteAmounts[i];

        while (!cin || cin.peek() != '\n'
            || !isValidWasteAmount(
                weeklyWasteAmounts[i], minimum, maximum))
        {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Invalid amount. Enter a number between $"
                << minimum << " and $" << maximum << ": $";

            cin >> weeklyWasteAmounts[i];
        }

        cin.ignore(1000, '\n');
    }
}


// Calculates the total amount stored in the array.

double calculateTotalWaste(const double weeklyWasteAmounts[], int numberOfWeeks)
{
    double total = 0.0;

    for (int i = 0; i < numberOfWeeks; i++)
    {
        total += weeklyWasteAmounts[i];
    }

    return total;
}


// Calculates the average amount stored in the array.

double calculateAverageWaste(const double weeklyWasteAmounts[], int numberOfWeeks)
{
    double total = calculateTotalWaste(weeklyWasteAmounts, numberOfWeeks);

    return total / numberOfWeeks;
}


// Fills each FoodWasteSession structure with one week's information.
void fillFoodWasteSessions(FoodWasteSession sessions[],
    const double weeklyWasteAmounts[], int numberOfWeeks,
    double weeklyGroceryBudget, int wastePercent)
{
    for (int i = 0; i < numberOfWeeks; i++)
    {
        sessions[i].weekNumber = i + 1;
        sessions[i].moneyWasted = weeklyWasteAmounts[i];
        sessions[i].groceryBudget = weeklyGroceryBudget;
        sessions[i].wastePercentage = wastePercent;
    }
}


// Uses the struct array to display each week's stored information.
void displayFoodWasteSessions(ostream& output,
    const FoodWasteSession sessions[], int numberOfWeeks)
{
    const int WEEK_WIDTH = 10;
    const int MONEY_WIDTH = 18;
    const int PERCENT_WIDTH = 18;

    output << "\nWEEKLY FOOD WASTE SESSION DETAILS\n";
    output << left << setw(WEEK_WIDTH) << "Week"
        << right << setw(MONEY_WIDTH) << "Money Wasted"
        << setw(MONEY_WIDTH) << "Grocery Budget"
        << setw(PERCENT_WIDTH) << "Waste Percent" << '\n';

    output << setfill('-')
        << setw(WEEK_WIDTH + MONEY_WIDTH * 2 + PERCENT_WIDTH) << ""
        << setfill(' ') << '\n';

    for (int i = 0; i < numberOfWeeks; i++)
    {
        output << left << setw(WEEK_WIDTH) << sessions[i].weekNumber
            << right << setw(MONEY_WIDTH) << sessions[i].moneyWasted
            << setw(MONEY_WIDTH) << sessions[i].groceryBudget
            << setw(PERCENT_WIDTH) << sessions[i].wastePercentage
            << "%" << '\n';
    }
}




// Calculates weekly, monthly, and yearly grocery waste and savings.

void calculateWaste(double weeklyGroceryBudget, int wastePercent,
    double& weeklyWasteCost, double& monthlyWasteCost,
    double& yearlyWasteCost, double& monthlyGroceryCost,
    double& yearlyGroceryCost, double& weeklySavings,
    double& monthlySavings, double& yearlySavings)
{
    const int WEEKS_PER_YEAR = 52;
    const int MONTHS_PER_YEAR = 12;

    const double WASTE_CUT_FRACTION = 0.50;

    // Calculate weekly, monthly, and yearly grocery costs.

    yearlyGroceryCost = weeklyGroceryBudget * WEEKS_PER_YEAR;

    monthlyGroceryCost = yearlyGroceryCost / MONTHS_PER_YEAR;

    // Calculate food waste costs.

    weeklyWasteCost = weeklyGroceryBudget * (wastePercent / 100.0);

    yearlyWasteCost = weeklyWasteCost * WEEKS_PER_YEAR;

    monthlyWasteCost = yearlyWasteCost / MONTHS_PER_YEAR;

    // Calculate savings if waste is cut in half.

    weeklySavings = weeklyWasteCost * WASTE_CUT_FRACTION;

    monthlySavings = monthlyWasteCost * WASTE_CUT_FRACTION;

    yearlySavings = yearlyWasteCost * WASTE_CUT_FRACTION;
}


// Determines the waste level using the enum.

WasteLevel determineWasteLevel(int wastePercent, double weeklyWasteCost,
    int lowWastePercent, int highWastePercent, double highWeeklyWaste)
{
    // Compound Boolean conditions:
    // && means BOTH conditions must be true.
    // || means EITHER condition can be true.

    if (wastePercent <= lowWastePercent &&
        weeklyWasteCost < highWeeklyWaste)
    {
        return LOW;
    }
    else if (wastePercent >= highWastePercent ||
        weeklyWasteCost >= highWeeklyWaste)
    {
        return HIGH;
    }
    else
    {
        return MODERATE;
    }
}


// Returns advice based on the enum value.

string getWasteAdvice(WasteLevel wasteLevel)
{
    switch (wasteLevel)
    {
    case LOW:

        return "Keep it up - you use what you buy!";

    case MODERATE:

        return "Cook one \"use it up\" meal a week.";

    case HIGH:

        return "Buy less and shop with a list.";

    default:

        return "Review your grocery habits.";
    }
}


// Displays the formatted report to the console or a file.

void displayReport(ostream& output, int labelWidth, int moneyWidth,
    int tableWidth, int numberOfWeeks, int projectionWeeks,
    double weeklyGroceryBudget, double monthlyGroceryCost,
    double yearlyGroceryCost, double weeklyWasteCost,
    double monthlyWasteCost, double yearlyWasteCost,
    double weeklySavings, double monthlySavings, double yearlySavings,
    const string& favoriteDish, const string& spoiledIngredient,
    int wastePercent, WasteLevel wasteLevel, const string& wasteAdvice,
    const double weeklyWasteAmounts[], double totalArrayWaste,
    double averageArrayWaste, const FoodWasteSession sessions[])
{
    output << fixed << setprecision(2);

    output << '\n';

    output << setfill('=') << setw(tableWidth) << "" << setfill(' ') << '\n';

    output << "                     YOUR FOOD WASTE REPORT\n";

    output << setfill('=') << setw(tableWidth) << "" << setfill(' ') << '\n';

    // Display user answers.

    output << left;

    output << setw(labelWidth) << "Favorite dish to cook:"
        << favoriteDish << '\n';

    output << setw(labelWidth) << "Usually spoils first:"
        << spoiledIngredient << '\n';

    output << setw(labelWidth) << "Weekly grocery spending:"
        << '$' << weeklyGroceryBudget << '\n';

    output << setw(labelWidth) << "Share of groceries tossed:"
        << wastePercent << "%\n\n";

    // Display the food waste cost table.

    output << "COST OF FOOD WASTE (in dollars)\n";

    output << setfill('-') << setw(tableWidth) << "" << setfill(' ') << '\n';

    output << left << setw(labelWidth) << "Category"
        << right << setw(moneyWidth) << "Per Week"
        << setw(moneyWidth) << "Per Month"
        << setw(moneyWidth) << "Per Year" << '\n';

    output << setfill('-') << setw(tableWidth) << "" << setfill(' ') << '\n';

    output << left << setw(labelWidth) << "Groceries bought"
        << right << setw(moneyWidth) << weeklyGroceryBudget
        << setw(moneyWidth) << monthlyGroceryCost
        << setw(moneyWidth) << yearlyGroceryCost << '\n';

    output << left << setw(labelWidth) << "Food thrown out"
        << right << setw(moneyWidth) << weeklyWasteCost
        << setw(moneyWidth) << monthlyWasteCost
        << setw(moneyWidth) << yearlyWasteCost << '\n';

    output << left << setw(labelWidth) << "Saved if waste is halved"
        << right << setw(moneyWidth) << weeklySavings
        << setw(moneyWidth) << monthlySavings
        << setw(moneyWidth) << yearlySavings << '\n';

    output << setfill('-') << setw(tableWidth) << "" << setfill(' ') << '\n';

    // ===================== Week 06: Array Summary =====================

    output << "\nFOUR-WEEK FOOD WASTE SUMMARY\n";

    for (int i = 0; i < numberOfWeeks; i++)
    {
        output << "Week " << i + 1
            << " waste: $" << weeklyWasteAmounts[i] << '\n';
    }

    output << "Total waste over four weeks: $"
        << totalArrayWaste << '\n';

    output << "Average weekly waste: $"
        << averageArrayWaste << '\n';

    // ===================== Week 07: Struct Array Summary =====================
    displayFoodWasteSessions(output, sessions, numberOfWeeks);

    // ===================== Week 04: Running Totals =====================

    output << '\n' << projectionWeeks
        << "-WEEK RUNNING TOTALS (savings = waste cut in half)\n";

    output << setfill('-') << setw(tableWidth) << "" << setfill(' ') << '\n';

    output << left << setw(labelWidth) << "By the end of"
        << right << setw(moneyWidth) << "Bought"
        << setw(moneyWidth) << "Thrown Out"
        << setw(moneyWidth) << "Could Save" << '\n';

    output << setfill('-') << setw(tableWidth) << "" << setfill(' ') << '\n';

    for (int week = 1; week <= projectionWeeks; week++)
    {
        output << left << "Week " << setw(labelWidth - 5) << week
            << right << setw(moneyWidth) << weeklyGroceryBudget * week
            << setw(moneyWidth) << weeklyWasteCost * week
            << setw(moneyWidth) << weeklySavings * week << '\n';
    }

    output << setfill('-') << setw(tableWidth) << "" << setfill(' ') << "\n\n";

    // ===================== Enum Decision Structure =====================

    output << left << setw(labelWidth) << "Waste level:";

    switch (wasteLevel)
    {
    case LOW:

        output << "LOW\n";
        break;

    case MODERATE:

        output << "MODERATE\n";
        break;

    case HIGH:

        output << "HIGH\n";
        break;
    }

    output << setw(labelWidth) << "Recommendation:"
        << wasteAdvice << '\n';

    output << "Tip: Plan meals around your "
        << spoiledIngredient << " before it spoils.\n";

    output << "Cut your waste in half and keep $"
        << yearlySavings << " a year in your pocket!\n";

    output << setfill('=') << setw(tableWidth) << "" << setfill(' ') << '\n';
}


// Saves the report to report.txt.

void saveReport(int labelWidth, int moneyWidth, int tableWidth,
    int numberOfWeeks, int projectionWeeks,
    double weeklyGroceryBudget, double monthlyGroceryCost,
    double yearlyGroceryCost, double weeklyWasteCost,
    double monthlyWasteCost, double yearlyWasteCost,
    double weeklySavings, double monthlySavings, double yearlySavings,
    const string& favoriteDish, const string& spoiledIngredient,
    int wastePercent, WasteLevel wasteLevel, const string& wasteAdvice,
    const double weeklyWasteAmounts[], double totalArrayWaste,
    double averageArrayWaste, const FoodWasteSession sessions[])
{
    ofstream reportFile("report.txt");

    if (reportFile)
    {
        displayReport(reportFile, labelWidth, moneyWidth, tableWidth,
            numberOfWeeks, projectionWeeks,
            weeklyGroceryBudget, monthlyGroceryCost, yearlyGroceryCost,
            weeklyWasteCost, monthlyWasteCost, yearlyWasteCost,
            weeklySavings, monthlySavings, yearlySavings,
            favoriteDish, spoiledIngredient, wastePercent,
            wasteLevel, wasteAdvice, weeklyWasteAmounts,
            totalArrayWaste, averageArrayWaste, sessions);

        reportFile.close();
    }
    else
    {
        cout << "Unable to create report.txt.\n";
    }
}


// Displays the menu and validates the menu selection.

int displayMenu(int exitChoice)
{
    cout << '\n';

    cout << "==============================================\n";
    cout << "WHAT WOULD YOU LIKE TO DO NEXT?\n";

    cout << "  1 = Check if your ingredient is about to spoil\n";
    cout << "  2 = Plan a savings goal with the money you could save\n";
    cout << "  " << exitChoice << " = Exit\n";

    return validateIntegerInput(
        "Enter your choice (1-3): ", 1, exitChoice);
}


// ===================== Week 03: Spoilage Checker =====================

void runSpoilageChecker(const string& spoiledIngredient,
    const string& favoriteDish, int maxDaysLeft, int useSoonDays)
{
    int daysLeft = validateIntegerInput(
        "\nAbout how many days until your ingredient goes bad? ",
        0, maxDaysLeft);

    if (daysLeft == 0)
    {
        cout << "It may be past its prime - check it first, and when in doubt,\n";
        cout << "throw it out.\n";
    }
    else if (daysLeft <= useSoonDays)
    {
        cout << "Only " << daysLeft << " day(s) left - use it soon, maybe in your "
            << favoriteDish << ".\n";
    }
    else
    {
        cout << "You have " << daysLeft << " days. Plan it into a meal this week\n";
        cout << "so it doesn't end up in the trash.\n";
    }
}


// ===================== Week 03: Savings Goal Planner =====================

void planSavingsGoal(double weeklySavings, int weeksPerYear,
    double minimumGoalCost, double maximumGoalCost)
{
    string goalItem;

    cout << "\nWhat would you like to save up for (ex: a stand mixer)? ";

    getline(cin, goalItem);

    while (goalItem == "")
    {
        cout << "Please enter a savings goal: ";
        getline(cin, goalItem);
    }

    double goalCost = validateDoubleInput(
        "How much does it cost? $",
        minimumGoalCost, maximumGoalCost);

    // Compound Boolean condition:
    // Both conditions must be true to enter this block.

    if (weeklySavings > 0 && goalCost / weeklySavings <= weeksPerYear)
    {
        double weeksToGoal = goalCost / weeklySavings;

        cout << "Cutting your waste in half pays for "
            << goalItem << " in about "
            << setprecision(1) << weeksToGoal
            << setprecision(2) << " weeks!\n";
    }
    else if (weeklySavings > 0)
    {
        double weeksToGoal = goalCost / weeklySavings;

        cout << "That would take about "
            << setprecision(1) << weeksToGoal
            << setprecision(2) << " weeks of waste savings - more than a year.\n";

        cout << "Try a smaller goal, or cut more waste to get there faster.\n";
    }
    else
    {
        cout << "You don't waste any food, so there are no waste savings to put\n";
        cout << "toward " << goalItem << ". Nice work!\n";
    }
}