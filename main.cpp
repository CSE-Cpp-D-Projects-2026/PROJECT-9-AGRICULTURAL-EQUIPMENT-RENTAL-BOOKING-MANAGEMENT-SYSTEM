
#include<iostream>
#include "Customer.h"
using namespace std;
int main()
{
    customer c;
    int choice;
    int searchid;
    cout<<"CUSTOMER MANAGEMENT SYSTEM"<<endl;
    c.getcustomerdetails();
    do
    {
        cout<<"----- CUSTOMER MENU -----"<<endl;
        cout<<"1. Display customer details"<<endl;
        cout<<"2. Search customer"<<endl;
        cout<<"3. Update customer"<<endl;
        cout<<"4. Delete customer"<<endl;
        cout<<"5. Exit"<<endl;
        cout<<"Enter your choice :";
        cin>>choice;
        switch(choice)
        {
            case 1:
                c.displaycustomerdetails();
                break;
            case 2:
                cout<<"Enter customer ID to search :";
                cin>>searchid;

                if(c.searchcustomer(searchid))
                {
                    cout<<"Customer found!"<<endl;
                    c.displaycustomerdetails();
                }
                else
                {
                    cout<<"Customer not found!"<<endl;
                }
                break;
            case 3:
                if(c.getcid() != 0)
                {
                    c.updatecustomerdetails();
                }
                else
                {
                    cout<<"No customer record available!"<<endl;
                }
                break;
            case 4:
                if(c.getcid() != 0)
                {
                    c.deletecustomerdetails();
                }
                else
                {
                    cout<<"No customer record available!"<<endl;
                }
                break;
            case 5:
                cout<<"Exiting Customer Management System"<<endl;
                break;
            default:
                cout<<"Invalid choice!"<<endl;
        }
    }while(choice != 5);
    return 0;
}
