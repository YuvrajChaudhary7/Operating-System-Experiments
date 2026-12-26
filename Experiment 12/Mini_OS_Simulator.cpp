#include <iostream>
#include <string>
using namespace std;
int main()
{
    int choice;
    int memory = 1000;
    string fileName, fileData;
    do
    {
        cout << "\n===== MINI OPERATING SYSTEM =====";
        cout << "\n1. Process Management";
        cout << "\n2. Memory Management";
        cout << "\n3. File Management";
        cout << "\n4. Exit";
        cout << "\nEnter your choice: ";
        cin >> choice;
         
        switch(choice)
        {
            case 1:
                cout << "\n--- Process Management ---";
                cout << "\nProcess ID: 101";
                cout << "\nProcess Name: System Process";
                cout << "\nProcess State: Running";
                cout << "\nProcess Priority: High\n";
                break;
 
            case 2:
            {
                int amount;
                cout << "\nAvailable Memory: " << memory << " MB";
                cout << "\nEnter memory to allocate (MB): ";
                cin >> amount;
 
                if(amount <= memory && amount > 0)
                {
                    memory -= amount;
                    cout << "Memory allocated successfully!";
                    cout << "\nRemaining Memory: "
                         << memory << " MB\n";
                }
                else
                {
                    cout << "Memory allocation failed!\n";
                }
 
                cout << "\nEnter memory to release (MB): ";
                cin >> amount;
 
                if(amount > 0)
                {
                    memory += amount;
                    cout << "Memory released successfully!";
                    cout << "\nAvailable Memory: "
                         << memory << " MB\n";
                }
                break;
            }
 
            case 3:
            {
                int fileChoice;
 
                cout << "\n--- File Management ---";
                cout << "\n1. Create File";
                cout << "\n2. Read File";
                cout << "\n3. Delete File";
                cout << "\nEnter choice: ";
                cin >> fileChoice;
 
                if(fileChoice == 1)
                {
                    cout << "Enter file name: ";
                    cin >> fileName;
 
                    cout << "Enter file data: ";
                    cin.ignore();
                    getline(cin, fileData);
 
                    cout << "File created successfully!\n";
                }
                else if(fileChoice == 2)
                {
                    cout << "File Name: " << fileName;
                    cout << "\nFile Data: " << fileData << "\n";
                }
                else if(fileChoice == 3)
                {
                    fileName = "";
                    fileData = "";
                    cout << "File deleted successfully!\n";
                }
                                else
                {
                    cout << "Invalid file management choice!\n";
                }
                break;
            }
 
            case 4:
                cout << "\nExiting Mini OS Simulator...\n";
                break;
 
            default:
                cout << "\nInvalid choice! Try again.\n";
        }
 
    } while(choice != 4);
 
    return 0;
}