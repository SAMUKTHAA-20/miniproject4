#include <iostream>
#include <iomanip>
#include <string>
using namespace std;
class Consumer{
public:
    int consumerNo;
    string name;
    string password;
    int units;
    double billAmount;
    double gst;
    double discount;
    double surcharge;
    double totalBill;
    bool billGenerated;
    bool billPaid;
    Consumer(){
        units = 0;
        billAmount = 0;
        gst = 0;
        discount = 0;
        surcharge = 0;
        totalBill = 0;
        billGenerated = false;
        billPaid = false;
    }
    void calculateBill(){
        if(units <= 100){
            billAmount = units * 1.5;
        }else if(units <= 200){
            billAmount = (100 * 1.5) +
                         ((units - 100) * 2.5);
        }else if(units <= 500){
            billAmount = (100 * 1.5) +
                         (100 * 2.5) +
                         ((units - 200) * 4.0);
        }else{
            billAmount = (100 * 1.5) +
                         (100 * 2.5) +
                         (300 * 4.0) +
                         ((units - 500) * 6.0);
        }

        // Green Energy Discount
        if(units < 100){
            discount = billAmount * 0.10;
        }else{
            discount = 0;
        }

        // High Usage Surcharge
        if(units > 500){
            surcharge = 200;
        }else{
            surcharge = 0;
        }

        // GST
        gst = billAmount * 0.05;
        totalBill = billAmount + gst + surcharge - discount;
    }
};
int main(){
    Consumer c;
    int choice;
    bool registered = false;
    bool loggedIn = false;
    cout << fixed << setprecision(2);
    do
    {
        cout << "\n=================================\n";
        cout << " ELECTRICITY BILL MANAGEMENT\n";
        cout << "=================================\n";
        cout << "1. Register Consumer\n";
        cout << "2. Login\n";
        cout << "3. Generate Bill\n";
        cout << "4. Pay Bill\n";
        cout << "5. View Receipt\n";
        cout << "6. Exit\n";
        cout << "Enter Choice: ";
        cin >> choice;
        switch(choice){
            case 1:
            {
                cout << "\n----- Registration -----\n";
                cout << "Enter Consumer Number: ";
                cin >> c.consumerNo;
                cout << "Enter Name: ";
                cin >> c.name;
                cout << "Create Password: ";
                cin >> c.password;
                registered = true;
                cout << "\nConsumer Registered Successfully!\n";
                break;
            }

            case 2:
            {
                if(!registered){
                    cout << "\nPlease Register First!\n";
                    break;
                }
                int no;
                string pass;
                cout << "\n----- Login -----\n";
                cout << "Enter Consumer Number: ";
                cin >> no;
                cout << "Enter Password: ";
                cin >> pass;
                if(no == c.consumerNo &&
                   pass == c.password){
                    loggedIn = true;
                    cout << "\nLogin Successful!\n";
                }else{
                    cout << "\nInvalid Consumer Number or Password!\n";
                }

                break;
            }

            case 3:
            {
                if(!loggedIn){
                    cout << "\nPlease Login First!\n";
                    break;
                }
                cout << "\nEnter Units Consumed: ";
                cin >> c.units;
                c.calculateBill();
                c.billGenerated = true;
                cout << "\nBill Generated Successfully!\n";
                cout << "Total Bill Amount: "
                     << c.totalBill << endl;

                break;
            }

            case 4:
            {
                if(!c.billGenerated){
                    cout << "\nGenerate Bill First!\n";
                    break;
                }

                c.billPaid = true;
                cout << "\nPayment Successful!\n";
                break;
            }

            case 5:
            {
                if(!c.billGenerated){
                    cout << "\nNo Bill Available!\n";
                    break;
                }

                cout << "\n========== ELECTRICITY RECEIPT ==========\n";
                cout << "Consumer No   : "
                     << c.consumerNo << endl;
                cout << "Name          : "
                     << c.name << endl;
                cout << "Units Used    : "
                     << c.units << endl;
                cout << "Base Bill     : "
                     << c.billAmount << endl;
                cout << "GST (5%)      : "
                     << c.gst << endl;
                cout << "Discount      : "
                     << c.discount << endl;
                cout << "Surcharge     : "
                     << c.surcharge << endl;
                cout << "Total Bill    : "
                     << c.totalBill << endl;
                cout << "Payment Status: "
                     << (c.billPaid ? "PAID" : "UNPAID")
                     << endl;

                // Energy Rating
                cout << "Energy Rating : ";
                if(c.units < 100)
                    cout << "Excellent";
                else if(c.units < 300)
                    cout << "Good";
                else
                    cout << "High Consumption";
                cout << endl;
                break;
            }

            case 6:
            {
                cout << "\nThank You!\n";
                break;
            }
            default:
           {
                cout << "\nInvalid Choice!\n";
            }
        }
    } while(choice != 6);
    return 0;
}
