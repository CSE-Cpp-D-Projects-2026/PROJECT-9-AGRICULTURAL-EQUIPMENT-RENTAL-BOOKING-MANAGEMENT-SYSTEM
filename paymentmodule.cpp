
#include<iostream>
#include<string>
#include<vector>
using namespace std;
class payment
{
private:
    int paymentid;
    int bookingid;
    double amount;
    string paymentmethod;
    string paymentstatus;
public:
    void getpaymentdetails()
    {
        cout<<"Enter Payment ID: ";
        cin>>paymentid;
        cout<<"Enter Booking ID: ";
        cin>>bookingid;
        cout<<"Enter Payment Amount: ";
        cin>>amount;
        cin.ignore();
        cout<<"Enter Payment Method: ";
        getline(cin,paymentmethod);
        cout<<"Enter Payment Status (Paid/Pending): ";
        getline(cin,paymentstatus);
    }
    void displaypaymentdetails()
    {
        cout<<"\n----- PAYMENT DETAILS -----"<<endl;
        cout<<"Payment ID: "<<paymentid<<endl;
        cout<<"Booking ID: "<<bookingid<<endl;
        cout<<"Amount: "<<amount<<endl;
        cout<<"Payment Method: "<<paymentmethod<<endl;
        cout<<"Payment Status: "<<paymentstatus<<endl;
    }
    int getpaymentid()
    {
        return paymentid;
    }
    int getbookingid()
    {
        return bookingid;
    }
    double getamount()
    {
        return amount;
    }
    string getpaymentstatus()
    {
        return paymentstatus;
    }
    void updatepaymentdetails()
    {
        cout<<"\nEnter new payment details"<<endl;
        cout<<"Enter new Booking ID: ";
        cin>>bookingid;
        cout<<"Enter new Payment Amount: ";
        cin>>amount;
        cin.ignore();
        cout<<"Enter new Payment Method: ";
        getline(cin,paymentmethod);
        cout<<"Enter new Payment Status: ";
        getline(cin,paymentstatus);
        cout<<"Payment updated successfully!"<<endl;
    }
};
int main()
{
    vector<payment> payments;
    int choice;
    int searchid;
    int found;
    double totalrevenue;
    do
    {
        cout<<"\n===== PAYMENT MANAGEMENT SYSTEM ====="<<endl;
        cout<<"1. Add Payment"<<endl;
        cout<<"2. Display All Payments"<<endl;
        cout<<"3. Search Payment"<<endl;
        cout<<"4. Update Payment"<<endl;
        cout<<"5. Delete Payment"<<endl;
        cout<<"6. Display Total Revenue"<<endl;
        cout<<"7. Exit"<<endl;
        cout<<"Enter your choice: ";
        cin>>choice;
        switch(choice)
        {
            case 1:
            {
                payment p;
                bool duplicate = false;
                cout<<"\nEnter Payment Details"<<endl;
                p.getpaymentdetails();
                for(int i=0;i<payments.size();i++)
                {
                    if(payments[i].getpaymentid()==p.getpaymentid())
                    {
                        duplicate = true;
                        break;
                    }
                }
                if(duplicate)
                {
                    cout<<"Payment ID already exists!"<<endl;
                }
                else
                {
                    payments.push_back(p);
                    cout<<"Payment added successfully!"<<endl;
                }
                break;
            }
            case 2:
            {
                if(payments.empty())
                {
                    cout<<"No payment records available!"<<endl;
                }
                else
                {
                    for(int i=0;i<payments.size();i++)
                    {
                        payments[i].displaypaymentdetails();
                    }
                }

                break;
            }
            case 3:
            {
                cout<<"Enter Payment ID to search: ";
                cin>>searchid;
                found = -1;
                for(int i=0;i<payments.size();i++)
                {
                    if(payments[i].getpaymentid()==searchid)
                    {
                        found = i;
                        break;
                    }
                }
                if(found != -1)
                {
                    cout<<"Payment found!"<<endl;
                    payments[found].displaypaymentdetails();
                }
                else
                {
                    cout<<"Payment not found!"<<endl;
                }

                break;
            }
            case 4:
            {
                cout<<"Enter Payment ID to update: ";
                cin>>searchid;
                found = -1;
                for(int i=0;i<payments.size();i++)
                {
                    if(payments[i].getpaymentid()==searchid)
                    {
                        found = i;
                        break;
                    }
                }
                if(found != -1)
                {
                    payments[found].updatepaymentdetails();
                }
                else
                {
                    cout<<"Payment not found!"<<endl;
                }

                break;
            }
            case 5:
            {
                cout<<"Enter Payment ID to delete: ";
                cin>>searchid;
                found = -1;
                for(int i=0;i<payments.size();i++)
                {
                    if(payments[i].getpaymentid()==searchid)
                    {
                        found = i;
                        break;
                    }
                }
                if(found != -1)
                {
                    payments.erase(payments.begin()+found);
                    cout<<"Payment deleted successfully!"<<endl;
                }
                else
                {
                    cout<<"Payment not found!"<<endl;
                }

                break;
            }
            case 6:
            {
                totalrevenue = 0;
                for(int i=0;i<payments.size();i++)
                {
                    if(payments[i].getpaymentstatus()=="Paid")
                    {
                        totalrevenue += payments[i].getamount();
                    }
                }
                cout<<"Total Revenue: "<<totalrevenue<<endl;
                break;
            }
            case 7:
                cout<<"Exiting Payment Management System"<<endl;
                break;
            default:
                cout<<"Invalid choice!"<<endl;
        }
    }while(choice != 7);
    return 0;
}
