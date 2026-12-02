
#include<iostream>
#include<string>
#include<vector>
using namespace std;
class customer
{
private:
    string cname;
    string phoneno;
    int cid;
    string address;
public:
    void getcustomerdetails()
    {
        cout<<"Enter customer ID: ";
        cin>>cid;
        cin.ignore();
        cout<<"Enter customer name: ";
        getline(cin,cname);
        cout<<"Enter phone number: ";
        getline(cin,phoneno);
        cout<<"Enter address: ";
        getline(cin,address);
    }
    void displaycustomerdetails()
    {
        cout<<"\nCustomer ID: "<<cid<<endl;
        cout<<"Customer Name: "<<cname<<endl;
        cout<<"Phone Number: "<<phoneno<<endl;
        cout<<"Address: "<<address<<endl;
    }
    int getcid()
    {
        return cid;
    }
    string getcname()
    {
        return cname;
    }
    void updatecustomerdetails()
    {
        cin.ignore();
        cout<<"Enter new customer name: ";
        getline(cin,cname);
        cout<<"Enter new phone number: ";
        getline(cin,phoneno);
        cout<<"Enter new address: ";
        getline(cin,address);
        cout<<"Customer updated successfully!"<<endl;
    }
};
int main()
{
    vector<customer> customers;
    int choice;
    int searchid;
    int found;
    do
    {
        cout<<"\n===== CUSTOMER MANAGEMENT SYSTEM ====="<<endl;
        cout<<"1. Add Customer"<<endl;
        cout<<"2. Display All Customers"<<endl;
        cout<<"3. Search Customer"<<endl;
        cout<<"4. Update Customer"<<endl;
        cout<<"5. Delete Customer"<<endl;
        cout<<"6. Exit"<<endl;
        cout<<"Enter your choice: ";
        cin>>choice;
        switch(choice)
        {
            case 1:
            {
                customer c;
                bool duplicate = false;
                cout<<"\nEnter customer details"<<endl;
                c.getcustomerdetails();
                for(int i=0;i<customers.size();i++)
                {
                    if(customers[i].getcid()==c.getcid())
                    {
                        duplicate = true;
                        break;
                    }
                }
                if(duplicate)
                {
                    cout<<"Customer ID already exists!"<<endl;
                }
                else
                {
                    customers.push_back(c);
                    cout<<"Customer added successfully!"<<endl;
                }

                break;
            }
            case 2:
            {
                if(customers.empty())
                {
                    cout<<"No customer records available!"<<endl;
                }
                else
                {
                    for(int i=0;i<customers.size();i++)
                    {
                        cout<<"\n----- Customer "<<i+1<<" -----"<<endl;
                        customers[i].displaycustomerdetails();
                    }
                }

                break;
            }
            case 3:
            {
                cout<<"Enter customer ID to search: ";
                cin>>searchid;

                found = -1;
                for(int i=0;i<customers.size();i++)
                {
                    if(customers[i].getcid()==searchid)
                    {
                        found = i;
                        break;
                    }
                }
                if(found != -1)
                {
                    cout<<"Customer found!"<<endl;
                    customers[found].displaycustomerdetails();
                }
                else
                {
                    cout<<"Customer not found!"<<endl;
                }
                break;
            }
            case 4:
            {
                cout<<"Enter customer ID to update: ";
                cin>>searchid;
                found = -1;
                for(int i=0;i<customers.size();i++)
                {
                    if(customers[i].getcid()==searchid)
                    {
                        found = i;
                        break;
                    }
                }
                if(found != -1)
                {
                    customers[found].updatecustomerdetails();
                }
                else
                {
                    cout<<"Customer not found!"<<endl;
                }
                break;
            }
            case 5:
            {
                cout<<"Enter customer ID to delete: ";
                cin>>searchid;
                found = -1;
                for(int i=0;i<customers.size();i++)
                {
                    if(customers[i].getcid()==searchid)
                    {
                        found = i;
                        break;
                    }
                }
                if(found != -1)
                {
                    customers.erase(customers.begin()+found);
                    cout<<"Customer deleted successfully!"<<endl;
                }
                else
                {
                    cout<<"Customer not found!"<<endl;
                }

                break;
            }
            case 6:
                cout<<"Exiting Customer Management System"<<endl;
                break;
            default:
                cout<<"Invalid choice!"<<endl;
        }
    }while(choice != 6);
    return 0;
}
