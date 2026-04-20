/******************************************************************************

The purpose of this program is to use a class called Product to manage a list
of grocery store records, then allow the user to interact with them by either;
1-adding to current inventory
2-subtracting from current inventory
3-display the information for all records
4-exit the program, in doing so, print the past 5 transactions

*******************************************************************************/
//Preprocessor directives
#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <vector>
#include "Product.h"
using namespace std;


//Turn in this as main.cpp
int main()
{
    //Get name of the file from user
    string file;
    cout<<"Enter the file name: ";
    cin>>file;
    
    //Open file and perform validation
    ifstream reading;
    reading.open(file);
    if(!reading.is_open())
    cout<<"Error, unable to open file.";
    
    //Get the number of records from the file
    //to do this, read through each line of the file, then increment 
    int size=0;
    string line;
    while(getline(reading, line))
    {
        size++;
    }
    //Display size
    cout<<"There are "<< size <<" records in the file"<<endl<<endl;
    
    //Dynamically alocate size amount of storage for array of type Product
    Product *arr = new Product[size];
    
    //Close then re-open the file, we have reached the end and need to restart
    reading.close();
    reading.open(file);
    
    
    //Populate array
    //For each element in the array
    for(int i=0; i< size; i++)
    {
        //Create temporary variables to hold values
        string tempPLU;
        string tempName;
        int tempType;
        double tempPrice;
        int tempInventory;
        
        //Get values from file
        reading>>tempPLU;
        reading>>tempName;
        reading>>tempType;
        reading>>tempPrice;
        reading>>tempInventory;
        
        //Populate each element in the array the corresponding values
        arr[i].setProductAttributes(tempPLU,tempName,tempType,tempPrice,tempInventory);
    }
    
    //Display title card
    cout<<"Content of object array"<<endl;
    cout<<"-----------------------"<<endl;
    
    
    //Display array contents
    for(int i=0; i< size; i++)
    {
        //Display values using member functions
        cout<<"PLU: "<<right<<arr[i].getPLU()<<", ";
        cout<<left<<setw(17)<<arr[i].getName()<<", ";
        cout<<"type: "<<right<<arr[i].getType()<<", ";
        cout<<"unit price: "<<right<<setw(5)<<arr[i].getPrice()<<", ";
        cout<<"inventory: "<<right<<arr[i].getInventory()<<endl;
    }
    cout<<endl;
    
    //create integer to keep track of correct inputs, this is used later
    int corCount=0;
    
    //Create vector to hold the PLU and a seperate vector to hold the amount,
    //These will be used to hold the history for the extra credit
    vector<string> PLU;
    vector<int> amount;
    
    //Loop: Display menu
    while(true)
    {
        //Display menu of options
        cout<<"Menu"<<endl;
        cout<<"----"<<endl;
        cout<<"1->Add to inventory           , 2->Subtract from inventory"<<endl;
        cout<<"3->Print info for all products, 4->Exit"<<endl;
        
        //Get user choice
        int choice;
        cin>>choice;
        
        //Add to inventory of an object from array
        if(choice==1)
        {
            //Get the PLU of the object they wish to add to
            cout<<"Enter the PLU: ";
            string tempPLU;
            cin>>tempPLU;
            
            //creat an int to store the index and to keep count of iterations
            int index=0;
            int count=0;
            //create bool for input validation
            bool isValid=false;
            //scan through array until plu is found
            for(int i=0; i<size; i++)
            {
                if(arr[i].getPLU()==tempPLU)
                {
                    index = i;
                    isValid=true;
                    break;
                }
                count++;
            }
            //If not found, report error
            if(count==size&& !isValid)
            {
                cout<<"PLU not found"<<endl;
            }
            else
            {
            //Get the amount they wish to add
            cout<<"Enter amount to add: ";
            int num;
            cin>>num;
            if(num<=0)
            {
                cout<<"Amount must be > 0"<<endl;
            }
            else
            {
                arr[index].setInventory(num);
                corCount++;
                
                PLU.push_back(tempPLU);
                amount.push_back(num);
                
                
            }
            }
        }
        //Subtract from inventory of an object from array
        else if(choice==2)
        {
            //Get the PLU of the object they wish to subtract from
            cout<<"Enter the PLU: ";
            string tempPLU;
            cin>>tempPLU;
            
            //creat an int to store the index and to keep count of iterations
            int index=0;
            int count=0;
            //create bool for input validation
            bool isValid=false;
            //scan through array until plu is found
            for(int i=0; i<size; i++)
            {
                if(arr[i].getPLU()==tempPLU)
                {
                    index = i;
                    isValid=true;
                    break;
                }
                count++;
            }
            //If not found, report error
            if(count==size&& !isValid)
            {
                cout<<"PLU not found"<<endl;
            }
            else
            {
            //Get the amount they wish to subtract
            cout<<"Enter amount to subtract: ";
            int num;
            cin>>num;
            //Validate user response
            if(num<=0)
            {
                cout<<"Amount must be > 0"<<endl;
            }
            else
            {
            //IF the user tries to subtract more than what is currently in num
            if(arr[index].getInventory()<num)
            {
                //Change num to the value of inventory,
                //this way all that is subtracted is the remainder of inventory
                num=arr[index].getInventory();
            }
                //change num to be the negative version of num, then add it to inventory
                num*= -1;
                arr[index].setInventory(num);
               
                corCount++;
                PLU.push_back(tempPLU);
                amount.push_back(num);
            }
            }
        }
        //Display current inventory of all objects
        else if(choice==3)
        {
            cout<<"Current inventory"<<endl;
            cout<<"-----------------"<<endl;
            
            for(int i=0; i< size; i++)
                {
                    //Display values using member functions
                    cout<<"PLU: "<<right<<arr[i].getPLU()<<", ";
                    cout<<left<<setw(17)<<arr[i].getName()<<", ";
                    cout<<"type: "<<right<<arr[i].getType()<<", ";
                    cout<<"unit price: "<<right<<setw(5)<<arr[i].getPrice()<<", ";
                    cout<<"inventory: "<<right<<arr[i].getInventory()<<endl;
                }
        }
        //Exit loop, terminating program
        //Print out the past 5 changes made
        else if(choice==4)
        {
            //Display header
            cout<<"History of transactions"<<endl;
            cout<<"-----------------------"<<endl;
            
            //Enusre that we only Display the past 5 transactions
            int limit=0;
            
            //Count backwards from the most recent
            for(int i=corCount- 1; i>=0; i--)
            {
                cout<<"Transaction #: "<<i + 1<<", ";
                cout<<"PLU: "<<PLU[i]<<", ";
                if(amount[i]>0)
                cout<<"type: Add to inventory, amount: "<<amount[i]<<endl;
                else
                {
                cout<<"type: Subtract from inventory, amount: ";
                cout<<(amount[i] * -1)<<endl;
                }
                limit++;
                if(limit==5)
                break;
            }
            break;
        }
        
        cout<<endl;
    }

    return 0;
}