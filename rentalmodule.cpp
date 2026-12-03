
#include <iostream>
using namespace std;
class Rental
{
private:
    int bookingId;
    int customerId;
    int equipmentId;
    int startDay, startMonth, startYear;
    int endDay, endMonth, endYear;
    float dailyRate;
    int duration;
    float totalAmount;
    bool isLeapYear(int year)
    {
        if (year % 400 == 0)
            return true;

        if (year % 100 == 0)
            return false;

        if (year % 4 == 0)
            return true;

        return false;
    }
    int daysInMonth(int month, int year)
    {
        int days[] = {0, 31, 28, 31, 30, 31,
                      30, 31, 31, 30, 31, 30, 31};
        if (month == 2 && isLeapYear(year))
            return 29;
        return days[month];
    }
    bool validDate(int day, int month, int year)
    {
        if (year < 2000 || month < 1 || month > 12)
            return false;

        if (day < 1 || day > daysInMonth(month, year))
            return false;

        return true;
    }
    int convertToDays(int day, int month, int year)
    {
        int totalDays = 365 * (year - 1);
        totalDays += (year - 1) / 4;
        totalDays -= (year - 1) / 100;
        totalDays += (year - 1) / 400;
        for (int i = 1; i < month; i++)
        {
            totalDays += daysInMonth(i, year);
        }
        totalDays += day;
        return totalDays;
    }
public:
    void createRental()
    {
        cout << "\nEnter Booking ID: ";
        cin >> bookingId;
        cout << "Enter Customer ID: ";
        cin >> customerId;
        cout << "Enter Equipment ID: ";
        cin >> equipmentId;
        cout << "Enter Daily Rental Rate: ";
        cin >> dailyRate;
        if (dailyRate <= 0)
        {
            cout << "\nInvalid rental rate!\n";
            return;
        }
        cout << "\nEnter Starting Date (DD MM YYYY): ";
        cin >> startDay >> startMonth >> startYear;
        if (!validDate(startDay, startMonth, startYear))
        {
            cout << "\nInvalid starting date!\n";
            return;
        }
        cout << "Enter Ending Date (DD MM YYYY): ";
        cin >> endDay >> endMonth >> endYear;
        if (!validDate(endDay, endMonth, endYear))
        {
            cout << "\nInvalid ending date!\n";
            return;
        }
        int start = convertToDays(startDay, startMonth, startYear);
        int end = convertToDays(endDay, endMonth, endYear);
        if (end <= start)
        {
            cout << "\nEnding date must be after starting date!\n";
            return;
        }
        duration = end - start;
        totalAmount = duration * dailyRate;
        cout << "\nRental booking created successfully!\n";
    }
    void displayRental()
    {
        cout << "\n========== RENTAL DETAILS ==========\n";
        cout << "Booking ID: " << bookingId << endl;
        cout << "Customer ID: " << customerId << endl;
        cout << "Equipment ID: " << equipmentId << endl;
        cout << "Starting Date: "
             << startDay << "/"
             << startMonth << "/"
             << startYear << endl;
        cout << "Ending Date: "
             << endDay << "/"
             << endMonth << "/"
             << endYear << endl;
        cout << "Rental Duration: " << duration << " days" << endl;
        cout << "Daily Rental Rate: Rs. " << dailyRate << endl;
        cout << "Total Rental Amount: Rs. " << totalAmount << endl;
        cout << "====================================\n";
    }
};
int main()
{
    Rental rental;
    int choice;
    bool bookingCreated = false;
    do
    {
        cout << "\n===== RENTAL BOOKING MANAGEMENT =====\n";
        cout << "1. Create Rental Booking\n";
        cout << "2. Display Rental Details\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice)
        {
            case 1:
                rental.createRental();
                bookingCreated = true;
                break;
            case 2:
                if (bookingCreated)
                {
                    rental.displayRental();
                }
                else
                {
                    cout << "\nNo rental booking available!\n";
                }
                break;
            case 3:
                cout << "\nExiting Rental Module...\n";
                break;
            default:
                cout << "\nInvalid choice! Try again.\n";
        }
    } while (choice != 3);
    return 0;
}
