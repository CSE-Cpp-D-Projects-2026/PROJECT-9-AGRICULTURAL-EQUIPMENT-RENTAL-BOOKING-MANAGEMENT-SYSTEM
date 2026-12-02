
#include <iostream>
#include <string>
#include <vector>
#include "Equipment.h"

using namespace std;

int main()
{
    vector<Equipment> equipmentList;
    int choice;

    do
    {
        cout << "\n===== EQUIPMENT MANAGEMENT =====\n";
        cout << "1. Add Equipment\n";
        cout << "2. Display Equipment\n";
        cout << "3. Search Equipment\n";
        cout << "4. Modify Equipment\n";
        cout << "5. Update Equipment Status\n";
        cout << "6. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        if (choice == 1)
        {
            int id, capacity;
            float price;
            string name, category, condition;

            cout << "\nEnter Equipment ID: ";
            cin >> id;

            bool found = false;

            for (int i = 0; i < equipmentList.size(); i++)
            {
                if (equipmentList[i].getEquipmentID() == id)
                {
                    found = true;
                    break;
                }
            }

            if (found == true)
            {
                cout << "\nEquipment ID already exists!\n";
            }
            else
            {
                cout << "Enter Equipment Name: ";
                cin.ignore();
                getline(cin, name);

                cout << "Enter Category: ";
                getline(cin, category);

                cout << "Enter Capacity: ";
                cin >> capacity;

                cout << "Enter Rental Price per day: ";
                cin >> price;

                cout << "Enter Condition: ";
                cin.ignore();
                getline(cin, condition);

                Equipment e(id, name, category, capacity, price,
                            condition, "Available");

                equipmentList.push_back(e);

                cout << "\nEquipment added successfully!\n";
            }
        }

        else if (choice == 2)
        {
            if (equipmentList.empty())
            {
                cout << "\nNo equipment available.\n";
            }
            else
            {
                cout << "\n===== EQUIPMENT DETAILS =====\n";

                for (int i = 0; i < equipmentList.size(); i++)
                {
                    cout << "\nEquipment " << i + 1 << endl;
                    equipmentList[i].displayEquipment();
                }
            }
        }

        else if (choice == 3)
        {
            int id;
            bool found = false;

            cout << "\nEnter Equipment ID to search: ";
            cin >> id;

            for (int i = 0; i < equipmentList.size(); i++)
            {
                if (equipmentList[i].getEquipmentID() == id)
                {
                    cout << "\nEquipment found!\n";
                    equipmentList[i].displayEquipment();
                    found = true;
                    break;
                }
            }

            if (found == false)
            {
                cout << "\nEquipment not found!\n";
            }
        }

        else if (choice == 4)
        {
            int id;
            bool found = false;

            cout << "\nEnter Equipment ID to modify: ";
            cin >> id;

            for (int i = 0; i < equipmentList.size(); i++)
            {
                if (equipmentList[i].getEquipmentID() == id)
                {
                    string name, category, condition;
                    int capacity;
                    float price;

                    cout << "Enter new Equipment Name: ";
                    cin.ignore();
                    getline(cin, name);

                    cout << "Enter new Category: ";
                    getline(cin, category);

                    cout << "Enter new Capacity: ";
                    cin >> capacity;

                    cout << "Enter new Price: ";
                    cin >> price;

                    cout << "Enter new Condition: ";
                    cin.ignore();
                    getline(cin, condition);

                    equipmentList[i].setEquipmentName(name);
                    equipmentList[i].setCategory(category);
                    equipmentList[i].setCapacity(capacity);
                    equipmentList[i].setPrice(price);
                    equipmentList[i].setCondition(condition);

                    cout << "\nEquipment updated successfully!\n";

                    found = true;
                    break;
                }
            }

            if (found == false)
            {
                cout << "\nEquipment not found!\n";
            }
        }

        else if (choice == 5)
        {
            int id;
            bool found = false;

            cout << "\nEnter Equipment ID: ";
            cin >> id;

            for (int i = 0; i < equipmentList.size(); i++)
            {
                if (equipmentList[i].getEquipmentID() == id)
                {
                    string status;

                    cout << "Enter new Status (Available/Rented/Maintenance): ";
                    cin.ignore();
                    getline(cin, status);

                    if (status == "Available" || status == "Rented" ||
                        status == "Maintenance")
                    {
                        equipmentList[i].setStatus(status);
                        cout << "\nStatus updated successfully!\n";
                    }
                    else
                    {
                        cout << "\nInvalid status!\n";
                    }

                    found = true;
                    break;
                }
            }

            if (found == false)
            {
                cout << "\nEquipment not found!\n";
            }
        }

        else if (choice == 6)
        {
            cout << "\nThank you!\n";
        }

        else
        {
            cout << "\nInvalid choice. Try again.\n";
        }

    } while (choice != 6);

    return 0;
}
