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

class FoodWastePlanner
{
private:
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
    
    // ===================== Named constants =====================
    static const int NUMBER_OF_WEEKS = 4;
    static const int WEEKS_PER_YEAR = 52;
    static const int MONTHS_PER_YEAR = 12;
    static const int PROJECTION_WEEKS = 4;
    static const int EXIT_CHOICE = 3;

    const double MIN_WEEKLY_BUDGET = 1.00;
    const double MAX_WEEKLY_BUDGET = 2000.00;
    const int MIN_WASTE_PERCENT = 0;
    const int MAX_WASTE_PERCENT = 100;
    const int LOW_WASTE_PERCENT = 10;
    const int HIGH_WASTE_PERCENT = 25;
    const double HIGH_WEEKLY_WASTE = 25.00;
    const double MIN_WASTE_AMOUNT = 0.00;
    const double MAX_WASTE_AMOUNT = 2000.00;
    const double WASTE_CUT_FRACTION = 0.50;
    const int MAX_DAYS_LEFT = 60;
    const int USE_SOON_DAYS = 2;
    const double MIN_GOAL_COST = 1.00;
    const double MAX_GOAL_COST = 10000.00;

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

    

    // Displays the welcome banner.
    void displayBanner()
    {
        cout << setfill('=') << setw(TABLE_WIDTH) << "" << setfill(' ') << '\n';
        cout << "             WELCOME TO THE LEFTOVER RESCUE PLANNER\n";
        cout << "        Find out what wasted food is really costing you,\n";
        cout << "      and how much you could save by using it up in time.\n";
        cout << setfill('=') << setw(TABLE_WIDTH) << "" << setfill(' ') << '\n';
        cout << "Answer 4 quick questions to get your personal food waste report.\n\n";
    }

    // Changes the console text color on Windows.
    void setConsoleColor(int colorCode)
    {
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
        SetConsoleTextAttribute(console, colorCode);
    }

    // Validates that a text answer is not empty.
    string validateStringInput(string prompt)
    {
        string answer;

        cout << prompt;
        getline(cin, answer);

        while (answer == "")
        {
            cout << "Please enter an answer: ";
            getline(cin, answer);
        }

        return answer;

    }


    // Validates a decimal number and checks its range.
    double validateDoubleInput(string prompt, double minimum, double maximum)
    {
        double number = 0.0;

        cout << prompt;
        cin >> number;

        while (!cin || cin.peek() != '\n' ||
            number < minimum || number > maximum)
        {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Invalid input. Enter a number from "
                << minimum << " to " << maximum << ": ";
            cin >> number;
        }

        cin.ignore(1000, '\n');
        return number;
    }


    // Validates a whole number and checks its range.
    int validateIntegerInput(string prompt, int minimum, int maximum)
    {
        int number = 0;

        cout << prompt;
        cin >> number;

        while (!cin || cin.peek() != '\n' ||
            number < minimum || number > maximum)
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


    // Collects the user's answers using the validation functions.
    void collectInput()
    {
        favoriteDish = validateStringInput(
            "What is your favorite dish to cook? ");

        spoiledIngredient = validateStringInput(
            "Which ingredient usually spoils before you use it? ");

        weeklyGroceryBudget = validateDoubleInput(
            "How much do you spend on groceries each week? $",
            MIN_WEEKLY_BUDGET, MAX_WEEKLY_BUDGET);

        wastePercent = validateIntegerInput(
            "About what percent of your groceries get thrown out (0-100)? ",
            MIN_WASTE_PERCENT, MAX_WASTE_PERCENT);
    }


    // Checks whether a weekly waste amount is within the allowed range.
    bool isValidWasteAmount(double amount)
    {
        return amount >= MIN_WASTE_AMOUNT &&
            amount <= MAX_WASTE_AMOUNT;
    }

    // Collects and validates the four weekly waste amounts.
    void fillWasteAmounts()
    {
        for (int i = 0; i < NUMBER_OF_WEEKS; i++)
        {
            cout << "Enter food waste amount for Week " << i + 1 << ": $";
            cin >> weeklyWasteAmounts[i];

            while (!cin || cin.peek() != '\n' ||
                !isValidWasteAmount(weeklyWasteAmounts[i]))
            {
                cin.clear();
                cin.ignore(1000, '\n');

                cout << "Invalid amount. Enter a number between $"
                    << MIN_WASTE_AMOUNT << " and $"
                    << MAX_WASTE_AMOUNT << ": $";
                cin >> weeklyWasteAmounts[i];
            }

            cin.ignore(1000, '\n');
        }
    }


    // Calculates the total amount stored in the weekly array.
    double calculateTotalWaste()
    {
        double total = 0.0;

        for (int i = 0; i < NUMBER_OF_WEEKS; i++)
        {
            total += weeklyWasteAmounts[i];
        }

        return total;
    }


    // Calculates the average weekly amount stored in the array.
    double calculateAverageWaste()
    {
        return calculateTotalWaste() / NUMBER_OF_WEEKS;
    }

    // Fills each structure with one week's information.
    void fillFoodWasteSessions()
    {
        for (int i = 0; i < NUMBER_OF_WEEKS; i++)
        {
            weeklySessions[i].weekNumber = i + 1;
            weeklySessions[i].moneyWasted = weeklyWasteAmounts[i];
            weeklySessions[i].groceryBudget = weeklyGroceryBudget;
            weeklySessions[i].wastePercentage = wastePercent;
        }
    }


    // Displays the structure array in a formatted table.
    void displayFoodWasteSessions(ostream& output)
    {
        const int WEEK_WIDTH = 10;
        const int MONEY_COLUMN_WIDTH = 18;
        const int PERCENT_WIDTH = 18;

        output << "\nWEEKLY FOOD WASTE SESSION DETAILS\n";
        output << left << setw(WEEK_WIDTH) << "Week"
            << right << setw(MONEY_COLUMN_WIDTH) << "Money Wasted"
            << setw(MONEY_COLUMN_WIDTH) << "Grocery Budget"
            << setw(PERCENT_WIDTH) << "Waste Percent" << '\n';

        output << setfill('-')
            << setw(WEEK_WIDTH + MONEY_COLUMN_WIDTH * 2 + PERCENT_WIDTH)
            << "" << setfill(' ') << '\n';

        for (int i = 0; i < NUMBER_OF_WEEKS; i++)
        {
            output << left << setw(WEEK_WIDTH) << weeklySessions[i].weekNumber
                << right << setw(MONEY_COLUMN_WIDTH) << weeklySessions[i].moneyWasted
                << setw(MONEY_COLUMN_WIDTH) << weeklySessions[i].groceryBudget
                << setw(PERCENT_WIDTH) << weeklySessions[i].wastePercentage
                << "%" << '\n';
        }
    }


    // Calculates weekly, monthly, and yearly waste and savings.
    void calculateWaste()
    {
        yearlyGroceryCost = weeklyGroceryBudget * WEEKS_PER_YEAR;
        monthlyGroceryCost = yearlyGroceryCost / MONTHS_PER_YEAR;

        weeklyWasteCost = weeklyGroceryBudget * (wastePercent / 100.0);
        yearlyWasteCost = weeklyWasteCost * WEEKS_PER_YEAR;
        monthlyWasteCost = yearlyWasteCost / MONTHS_PER_YEAR;

        weeklySavings = weeklyWasteCost * WASTE_CUT_FRACTION;
        monthlySavings = monthlyWasteCost * WASTE_CUT_FRACTION;
        yearlySavings = yearlyWasteCost * WASTE_CUT_FRACTION;
    }

    // Determines the waste level using compound Boolean conditions.
    WasteLevel determineWasteLevel()
    {
        if (wastePercent <= LOW_WASTE_PERCENT &&
            weeklyWasteCost < HIGH_WEEKLY_WASTE)
        {
            return LOW;
        }
        else if (wastePercent >= HIGH_WASTE_PERCENT ||
            weeklyWasteCost >= HIGH_WEEKLY_WASTE)
        {
            return HIGH;
        }
        else
        {
            return MODERATE;
        }
    }


    // Returns advice based on the enum value.
    string getWasteAdvice()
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

    // Displays the report to either the console or a file.
    void displayReport(ostream& output)
    {
        output << fixed << setprecision(2);
        output << '\n';
        output << setfill('=') << setw(TABLE_WIDTH) << "" << setfill(' ') << '\n';
        output << "                     YOUR FOOD WASTE REPORT\n";
        output << setfill('=') << setw(TABLE_WIDTH) << "" << setfill(' ') << '\n';

        output << left;
        output << setw(LABEL_WIDTH) << "Favorite dish to cook:"
            << favoriteDish << '\n';
        output << setw(LABEL_WIDTH) << "Usually spoils first:"
            << spoiledIngredient << '\n';
        output << setw(LABEL_WIDTH) << "Weekly grocery spending:"
            << '$' << weeklyGroceryBudget << '\n';
        output << setw(LABEL_WIDTH) << "Share of groceries tossed:"
            << wastePercent << "%\n\n";

        output << "COST OF FOOD WASTE (in dollars)\n";
        output << setfill('-') << setw(TABLE_WIDTH) << "" << setfill(' ') << '\n';
        output << left << setw(LABEL_WIDTH) << "Category"
            << right << setw(MONEY_WIDTH) << "Per Week"
            << setw(MONEY_WIDTH) << "Per Month"
            << setw(MONEY_WIDTH) << "Per Year" << '\n';
        output << setfill('-') << setw(TABLE_WIDTH) << "" << setfill(' ') << '\n';

        output << left << setw(LABEL_WIDTH) << "Groceries bought"
            << right << setw(MONEY_WIDTH) << weeklyGroceryBudget
            << setw(MONEY_WIDTH) << monthlyGroceryCost
            << setw(MONEY_WIDTH) << yearlyGroceryCost << '\n';

        output << left << setw(LABEL_WIDTH) << "Food thrown out"
            << right << setw(MONEY_WIDTH) << weeklyWasteCost
            << setw(MONEY_WIDTH) << monthlyWasteCost
            << setw(MONEY_WIDTH) << yearlyWasteCost << '\n';

        output << left << setw(LABEL_WIDTH) << "Saved if waste is halved"
            << right << setw(MONEY_WIDTH) << weeklySavings
            << setw(MONEY_WIDTH) << monthlySavings
            << setw(MONEY_WIDTH) << yearlySavings << '\n';

        output << setfill('-') << setw(TABLE_WIDTH) << "" << setfill(' ') << '\n';

        output << "\nFOUR-WEEK FOOD WASTE SUMMARY\n";
        for (int i = 0; i < NUMBER_OF_WEEKS; i++)
        {
            output << "Week " << i + 1
                << " waste: $" << weeklyWasteAmounts[i] << '\n';
        }


        output << "Total waste over four weeks: $" << totalArrayWaste << '\n';
        output << "Average weekly waste: $" << averageArrayWaste << '\n';

        // This function accesses the structure array.
        displayFoodWasteSessions(output);

        output << '\n' << PROJECTION_WEEKS
            << "-WEEK RUNNING TOTALS (savings = waste cut in half)\n";
        output << setfill('-') << setw(TABLE_WIDTH) << "" << setfill(' ') << '\n';
        output << left << setw(LABEL_WIDTH) << "By the end of"
            << right << setw(MONEY_WIDTH) << "Bought"
            << setw(MONEY_WIDTH) << "Thrown Out"
            << setw(MONEY_WIDTH) << "Could Save" << '\n';
        output << setfill('-') << setw(TABLE_WIDTH) << "" << setfill(' ') << '\n';

        for (int week = 1; week <= PROJECTION_WEEKS; week++)
        {
            output << left << "Week " << setw(LABEL_WIDTH - 5) << week
                << right << setw(MONEY_WIDTH) << weeklyGroceryBudget * week
                << setw(MONEY_WIDTH) << weeklyWasteCost * week
                << setw(MONEY_WIDTH) << weeklySavings * week << '\n';
        }

        output << setfill('-') << setw(TABLE_WIDTH) << "" << setfill(' ') << "\n\n";

        output << left << setw(LABEL_WIDTH) << "Waste level:";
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

        output << setw(LABEL_WIDTH) << "Recommendation:"
            << wasteAdvice << '\n';
        output << "Tip: Plan meals around your " << spoiledIngredient
            << " before it spoils.\n";
        output << "Cut your waste in half and keep $"
            << yearlySavings << " a year in your pocket!\n";
        output << setfill('=') << setw(TABLE_WIDTH) << "" << setfill(' ') << '\n';
    }

    // Saves the formatted report to report.txt.
    void saveReport(const string& filename)
    {
        ofstream reportFile(filename.c_str());

        if (reportFile)
        {
            displayReport(reportFile);
            reportFile.close();
        }
        else
        {
            cout << "Unable to create report.txt.\n";
        }
    }

    // Displays the menu and validates the menu selection.
    int displayMenu()
    {
        cout << "\n==============================================\n";
        cout << "WHAT WOULD YOU LIKE TO DO NEXT?\n";
        cout << "  1 = Check if your ingredient is about to spoil\n";
        cout << "  2 = Plan a savings goal with the money you could save\n";
        cout << "  " << EXIT_CHOICE << " = Exit\n";

        return validateIntegerInput("Enter your choice (1-3): ",
            1, EXIT_CHOICE);
    }

    // Runs the spoilage checker.
    void runSpoilageChecker()
    {
        int daysLeft = validateIntegerInput(
            "\nAbout how many days until your ingredient goes bad? ",
            0, MAX_DAYS_LEFT);

        if (daysLeft == 0)
        {
            cout << "It may be past its prime - check it first, and when in doubt,\n";
            cout << "throw it out.\n";
        }
        else if (daysLeft <= USE_SOON_DAYS)
        {
            cout << "Only " << daysLeft << " day(s) left - use it soon, maybe in your "
                << favoriteDish << ".\n";
        }
        else
        {
            cout << "You have " << daysLeft
                << " days. Plan it into a meal this week\n";
            cout << "so it doesn't end up in the trash.\n";
        }
    }



    // Helps the user estimate how long it will take to save for a goal.
    void planSavingsGoal()
    {
        string goalItem = validateStringInput(
            "\nWhat would you like to save up for (ex: a stand mixer)? ");

        double goalCost = validateDoubleInput(
            "How much does it cost? $", MIN_GOAL_COST, MAX_GOAL_COST);

        // Both conditions must be true to enter this block.
        if (weeklySavings > 0 && goalCost / weeklySavings <= WEEKS_PER_YEAR)
        {
            double weeksToGoal = goalCost / weeklySavings;
            cout << "Cutting your waste in half pays for " << goalItem
                << " in about " << setprecision(1) << weeksToGoal
                << setprecision(2) << " weeks!\n";
        }
        else if (weeklySavings > 0)
        {
            double weeksToGoal = goalCost / weeklySavings;
            cout << "That would take about " << setprecision(1) << weeksToGoal
                << setprecision(2)
                << " weeks of waste savings - more than a year.\n";
            cout << "Try a smaller goal, or cut more waste to get there faster.\n";
        }
        else
        {
            cout << "You don't waste any food, so there are no waste savings to put\n";
            cout << "toward " << goalItem << ". Nice work!\n";
        }
    }

public:
    // Constructor initializes numeric member variables and arrays.
    FoodWastePlanner()
    {
        weeklyGroceryBudget = 0.0;
        wastePercent = 0;
        weeklyWasteCost = 0.0;
        monthlyWasteCost = 0.0;
        yearlyWasteCost = 0.0;
        monthlyGroceryCost = 0.0;
        yearlyGroceryCost = 0.0;
        weeklySavings = 0.0;
        monthlySavings = 0.0;
        yearlySavings = 0.0;
        wasteLevel = MODERATE;
        totalArrayWaste = 0.0;
        averageArrayWaste = 0.0;

        for (int i = 0; i < NUMBER_OF_WEEKS; i++)
        {
            weeklyWasteAmounts[i] = 0.0;
            weeklySessions[i].weekNumber = 0;
            weeklySessions[i].moneyWasted = 0.0;
            weeklySessions[i].groceryBudget = 0.0;
            weeklySessions[i].wastePercentage = 0;
        }
    }

    // Public member function: displays the report on the screen.
    void showReport()
    {
        displayReport(cout);
    }

    // Public member function: saves the report using the requested filename.
    void saveReportToFile(const string& filename)
    {
        saveReport(filename);
    }

    // Public member function: returns the average waste from the four weeks.
    double computeAverageWeeklyWaste()
    {
        return averageArrayWaste;
    }

    // Public member function that runs the complete program.
    void run()
    {
        cout << fixed << setprecision(2);

        setConsoleColor(11);
        displayBanner();
        setConsoleColor(7);

        collectInput();
        calculateWaste();

        wasteLevel = determineWasteLevel();
        wasteAdvice = getWasteAdvice();

        cout << "\nFOUR-WEEK FOOD WASTE TRACKER\n";
        cout << "Enter how much money you threw away in each week.\n\n";

        fillWasteAmounts();
        totalArrayWaste = calculateTotalWaste();
        averageArrayWaste = calculateAverageWaste();
        fillFoodWasteSessions();

        showReport();
        saveReportToFile("report.txt");

        setConsoleColor(10);
        cout << "\nYour report was also saved to report.txt\n";
        setConsoleColor(7);

        int menuChoice;

        // The do-while loop repeats until the user chooses Exit.
        do
        {
            menuChoice = displayMenu();

            switch (menuChoice)
            {
            case 1:
                runSpoilageChecker();
                break;

            case 2:
                planSavingsGoal();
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
    }



};


// Main creates an object of the class and calls its public run function.
int main()
{
    FoodWastePlanner planner;
    planner.run();

    return 0;
}



