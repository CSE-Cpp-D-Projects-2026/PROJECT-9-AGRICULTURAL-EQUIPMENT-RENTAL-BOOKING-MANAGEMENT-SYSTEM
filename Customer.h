#include<iostream>
#include<string>
using namespace std;
class customer
{
    private:
     string cname;
     string phoneno;
     int cid;
     string address; 
    public:
      void getcustomerdetails();
      void displaycustomerdetails();
      int getcid();
      string getcname();
      void updatecustomerdetails();
      bool searchcustomer(int searchid);
      void deletecustomerdetails();
};








