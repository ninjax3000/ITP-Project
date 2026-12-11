
#include <iostream>
#include <string>
using namespace std;

const int MAX = 100;

// Function to get category name
string getCategoryName(int c)
{
    switch (c)
    {
        case 1: return "Food";
        case 2: return "Transport";
        case 3: return "Books";
        case 4: return "Rent";
        case 5: return "Entertainment";
        case 6: return "Other";
        default: return "Unknown";
    }
}

// Function to display menu
void showMenu()
{
    cout << "\n===== STUDENT FINANCE TRACKER =====\n";
    cout << "1. Add Income\n";
    cout << "2. Add Expense\n";
    cout << "3. View Transactions\n";
    cout << "4. Spending by Category\n";
    cout << "5. Financial Health Check\n";
    cout << "6. Savings Projection\n";
    cout << "7. Exit\n";
    cout << "Enter your choice: ";
}

int main()
{
    // Arrays to store transactions
    char type[MAX];
    int category[MAX];
    double amount[MAX];
    string note[MAX];

    int count = 0;
    int choice;

    do
    {
        showMenu();
        cin >> choice;

        switch (choice)
        {
            // ADD INCOME
            case 1:
            {
                if (count >= MAX)
                {
                    cout << "Storage is full!\n";
                }
                else
                {
                    double a;

                    cout << "Enter income amount: ";
                    cin >> a;

                    while (a <= 0)
                    {
                        cout << "Enter a positive amount: ";
                        cin >> a;
                    }

                    cout << "Enter income source: ";
                    cin.ignore();
                    getline(cin, note[count]);

                    type[count] = 'I';
                    category[count] = 0;
                    amount[count] = a;

                    count++;

                    cout << "Income added successfully!\n";
                }

                break;
            }

            // ADD EXPENSE
            case 2:
            {
                if (count == MAX)
                {
                    cout << "Storage is full!\n";
                }
                else
                {
                    double a;
                    int c;

                    cout << "Enter expense amount: ";
                    cin >> a;

                    while (a <= 0)
                    {
                        cout << "Enter a positive amount: ";
                        cin >> a;
                    }

                    cout << "\nExpense Categories:\n";

                    for (int i = 1; i <= 6; i++)
                    {
                        cout << i << ". " << getCategoryName(i) << endl;
                    }

                    cout << "Choose category (1-6): ";
                    cin >> c;

                    while (c < 1 || c > 6)
                    {
                        cout << "Invalid category. Try again: ";
                        cin >> c;
                    }

                    cout << "Enter description: ";
                    cin.ignore();
                    getline(cin, note[count]);

                    type[count] = 'E';
                    category[count] = c;
                    amount[count] = a;

                    count++;

                    cout << "Expense added successfully!\n";
                }

                break;
            }

            // VIEW TRANSACTIONS
            case 3:
            {
                if (count == 0)
                {
                    cout << "No transactions available.\n";
                }
                else
                {
                    cout << "\n===== ALL TRANSACTIONS =====\n";

                    for (int i = 0; i < count; i++)
                    {
                        cout << "\nTransaction " << i + 1 << endl;

                        if (type[i] == 'I')
                        {
                            cout << "Type: Income\n";
                            cout << "Source: " << note[i] << endl;
                        }
                        else
                        {
                            cout << "Type: Expense\n";
                            cout << "Category: "
                                 << getCategoryName(category[i]) << endl;
                            cout << "Description: " << note[i] << endl;
                        }

                        cout << "Amount: " << amount[i] << endl;
                    }
                }

                break;
            }

            // SPENDING BY CATEGORY
            case 4:
            {
                double totalExpense = 0;

                for (int i = 0; i < count; i++)
                {
                    if (type[i] == 'E')
                    {
                        totalExpense = totalExpense + amount[i];
                    }
                }

                if (totalExpense == 0)
                {
                    cout << "No expenses recorded.\n";
                }
                else
                {
                    cout << "\n===== SPENDING BY CATEGORY =====\n";

                    for (int c = 1; c <= 6; c++)
                    {
                        double categoryTotal = 0;

                        for (int i = 0; i < count; i++)
                        {
                            if (type[i] == 'E' && category[i] == c)
                            {
                                categoryTotal = categoryTotal + amount[i];
                            }
                        }

                        cout << getCategoryName(c) << ": "
                             << categoryTotal << endl;
                    }

                    cout << "Total Expenses: " << totalExpense << endl;
                }

                break;
            }

            // FINANCIAL HEALTH CHECK
            case 5:
            {
                double income = 0;
                double expense = 0;

                for (int i = 0; i < count; i++)
                {
                    if (type[i] == 'I')
                    {
                        income = income + amount[i];
                    }
                    else
                    {
                        expense = expense + amount[i];
                    }
                }

                double balance = income - expense;

                cout << "\n===== FINANCIAL HEALTH =====\n";
                cout << "Total Income: " << income << endl;
                cout << "Total Expenses: " << expense << endl;
                cout << "Remaining Balance: " << balance << endl;

                if (income == 0)
                {
                    if (expense > 0)
                    {
                        cout << "Warning: You have expenses but no income!\n";
                    }
                    else
                    {
                        cout << "No financial records available.\n";
                    }
                }
                else
                {
                    double rate = (expense / income) * 100;

                    cout << "Income Spent: " << rate << "%\n";

                    if (rate <= 50)
                    {
                        cout << "Excellent! You are saving well.\n";
                    }
                    else if (rate <= 80)
                    {
                        if (balance > 0)
                        {
                            cout << "Good! You have money remaining.\n";
                        }
                        else
                        {
                            cout << "Your balance is getting low.\n";
                        }
                    }
                    else
                    {
                        if (balance >= 0)
                        {
                            cout << "Warning! You are spending most of your income.\n";
                        }
                        else
                        {
                            cout << "You are spending more than your income!\n";
                        }
                    }
                }

                break;
            }

            // SAVINGS PROJECTION
            case 6:
            {
                double weekly;
                int months;
                double total = 0;

                cout << "Enter weekly savings amount: ";
                cin >> weekly;

                while (weekly < 0)
                {
                    cout << "Enter a valid amount: ";
                    cin >> weekly;
                }

                cout << "Enter number of months: ";
                cin >> months;

                while (months <= 0)
                {
                    cout << "Enter a positive number of months: ";
                    cin >> months;
                }

                for (int m = 1; m <= months; m++)
                {
                    cout << "\nMonth " << m << endl;

                    for (int w = 1; w <= 4; w++)
                    {
                        total = total + weekly;

                        cout << "Week " << w
                             << " - Total Savings: " << total << endl;
                    }
                }

                cout << "\nTotal Savings After "
                     << months << " Months: " << total << endl;

                break;
            }

            // EXIT
            case 7:
            {
                cout << "Thank you for using Student Finance Tracker!\n";
                break;
            }

            default:
            {
                cout << "Invalid choice. Please select 1-7.\n";
            }
        }

    } while (choice != 7);

    return 0;
}
