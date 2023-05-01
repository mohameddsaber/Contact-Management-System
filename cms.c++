#include<iostream>
#include<fstream>
#include<string>


using namespace std;

struct information
{
    string firstName, lastName, phoneNumber, email, gender, category;
};


information* read_from_file(information arr[], int& size)    //reading information and saving it to the array
{
    fstream myfile;
    myfile.open("Contacts.txt");
    int i = 0;


    if (myfile.peek() == -1)          //checking if the file is empty
    {
        size = 0;
    }

    while (!myfile.eof() && myfile.peek() != -1)
    {

        getline(myfile, arr[i].firstName);
        getline(myfile, arr[i].lastName);
        getline(myfile, arr[i].phoneNumber);
        getline(myfile, arr[i].email);
        getline(myfile, arr[i].gender);
        getline(myfile, arr[i].category);
        i++;
    }
    myfile.close();
    return arr;
}

void write(information* arr, int& size)         //saving information from the array to the text files
{
    ofstream myfile;
    myfile.open("Contacts.txt", ios::trunc);
    for (int i = 0; i < size; i++) 
    {
        myfile << arr[i].firstName << "\n" << arr[i].lastName << "\n" << arr[i].phoneNumber << "\n" << arr[i].email << "\n" << arr[i].gender << "\n" << arr[i].category << "\n";
    }
    ofstream num;
    num.open("numberofcontacts.txt", ios::trunc);
    num << size;
    num.close();
    myfile.close();
}

information* add(information arr[], int& size, int& i)  //add new contact
{
    int choice;
    string input;
    //choices from the main menu
    bool isTrue = true;

    while (isTrue) 
    {
        cout << "\nType 0 if you want to go back or type 1 if you want to proceed to adding a new contact : ";
        cin >> input;
        if (input == "0") choice = 0;
        else if (input == "1") choice = 1;
        else choice = -1;

        if (choice == 0)
            return arr;
        else if (choice == 1)
        {
            size++;
            cout << "\nEnter the First Name : ";
            cin.ignore();
            getline(cin, arr[i].firstName);

            cout << "\nEnter the Last Name : ";
            getline(cin, arr[i].lastName);


            bool isCategory = false;
            while (isCategory == false) 
            {

                cout << "\nEnter the category you would like to add the contact in : " << endl;
                cout << "\nfamily, friends, work" << endl;
                cin >> arr[i].category;
                if (arr[i].category == "family" || arr[i].category == "friends" || arr[i].category == "work") 
                {
                    isCategory = true;

                }
                else
                    cout << "\nInvalid Category";
            }

            bool isPhone = false;
            while (isPhone == false) 
            {
                cout << "\nEnter the Phone Number without using spaces : ";
                bool isLetter = false;
                bool isNumber = true;
                bool noSpace = false;
                cin.ignore();
                getline(cin, arr[i].phoneNumber);
                if (arr[i].phoneNumber.find(' ') == -1) noSpace = true;

                for (int j = 0; j < arr[i].phoneNumber.size(); j++) 
                {
                    if (!isdigit(arr[i].phoneNumber[j]))
                    {
                        isLetter = true;
                        break;
                    }

                }
                if (!isLetter && noSpace)
                    isPhone = true;
                else
                    cout << "Invalid phone number.\nPlease use only numbers.\n";
            }
            bool isCorrect = false;
            while (isCorrect == false) 
            {
                cout << "\nEnter the E-mail : ";
                cin >> arr[i].email;
                bool isAt = false, isDot = false;
                int indexAt = 0, indexDot = 0, count = 0;
                for (int j = 0; j < arr[i].email.size(); j++) 
                {
                    if (arr[i].email[j] == '@') 
                    {
                        isAt = true;
                        indexAt = j;
                        count++;
                    }
                    if (arr[i].email[j] == '.') 
                    {
                        isDot = true;
                        indexDot = j;
                    }
                }
                if (isDot == true && isAt == true && indexAt < indexDot && count == 1)
                    isCorrect = true;
                else
                    cout << "\nInvalid E-mail address.\n";
            }
            bool isGender = false;
            while (isGender == false) 
            {
                cout << "\nEnter the Gender (male or female) : ";
                cin >> arr[i].gender;
                if (arr[i].gender == "male" || arr[i].gender == "female")
                    isGender = true;
                else
                    cout << "\nInvalid gender.\nPlease use lowercase letters only while typing the gender.\n";
            }
            i++;
            isTrue = false;
        }
        else
            cout << "Wrong choice!!!";
    }
    system("cls");
    cout << "\n\nContact added successfully!\n\n";
    system("pause");   //pausing the system to let the user know that it was added

    return arr;

}
void search_contact(information arr[], int& size)
{
    string firstName, lastName;
    cout << "\nEnter the First Name of the contact to be searched: ";
    cin >> firstName;
    cout << "\nEnter the Last Name of the contact to be searched: ";
    cin >> lastName;

    for (int i = 0; i < size; i++) 
    {
        if (arr[i].firstName == firstName && arr[i].lastName == lastName)
        {
            cout << arr[i].phoneNumber << "  " << arr[i].gender << "   " << arr[i].email << "   " << arr[i].category;
        }
        else
        {
            cout << " name not found";
        }
    }
}
void edit(information arr[], int& size)
{
    string firstName, lastName;
    cout << "\nEnter the First Name of the contact to edit: ";
    cin >> firstName;
    cout << "\nEnter the Last Name of the contact to edit: ";
    cin >> lastName;
    bool found = false;
    for (int i = 0; i < size; i++)
    {
        if (arr[i].firstName == firstName && arr[i].lastName == lastName)
        {
            found = true;
            //size++;
            cout << "\nEnter the new First Name : ";
            cin >> arr[i].firstName;
            cout << "\nEnter the new Last Name : ";
            cin >> arr[i].lastName;
            cout << "\nEnter Edited phone number : ";
            cin >> arr[i].phoneNumber;

            bool isCorrect = false;

            while (isCorrect == false) 
            {
                cout << "\nEnter the E-mail : ";
                cin >> arr[i].email;
                bool isAt = false, isDot = false;
                int indexAt = 0, indexDot = 0, count = 0;
                for (int j = 0; j < arr[i].email.size(); j++) 
                {
                    if (arr[i].email[j] == '@') 
                    {
                        isAt = true;
                        indexAt = j;
                        count++;
                    }
                    if (arr[i].email[j] == '.') 
                    {
                        isDot = true;
                        indexDot = j;
                    }
                }
                if (isDot == true && isAt == true && indexAt < indexDot && count == 1)
                    isCorrect = true;
                else
                    cout << "\nInvalid E-mail address.\n";

                cout << "\nEnter the category : ";//filtering
                cout << "family" << ", " << "friends" << ", " << "work" << endl;
                bool isCat = false;
                while (isCat == false) 
                {
                    cin >> arr[i].category;
                    if (arr[i].category == "family" || arr[i].category == "friends" || arr[i].category == "work") 
                    {
                        isCat = true;
                    }
                    else
                        isCat = false;
                    cout << "\nInvalid Category";
                }//filtering cout<<"Invalid Category";




                cout << "\nContact edited successfully!\n";
                break;
            }

        }
    }
}

void delete_contact(information arr[], int& size)
{
    string firstName, lastName;
    cout << "\nEnter the First Name of the contact to be deleted: ";
    cin >> firstName;
    cout << "\nEnter the Last Name of the contact to be deleted: ";
    cin >> lastName;
    bool found = false;
    for (int i = 0; i < size; i++) 
    {
        if (arr[i].firstName == firstName && arr[i].lastName == lastName) 
        {
            found = true;
            for (int j = i; j < size - 1; j++) 
            {
                arr[j] = arr[j + 1];
            }
            size--;
            cout << "\nContact deleted successfully!\n";
            break;
        }
    }
    if (!found) 
    {
        cout << "\nContact not found!\n";
    }
    system("pause");
}

void filtering(information arr[], int& size) 
{
    cout << "enter the number of the category you would like to filter by __ (1) Family __ or __ (2) Friends __ or __ (3) Work : " << endl;
    int category;
    cin >> category;
    bool contact = false;
        switch (category)
        {
        case 1:
            for (int i = 0; i < size; i++)
            {
                if (arr[i].category == "family")
                {
                    cout << "\nName: " << arr[i].firstName << endl;
                    cout << "Phone: " << arr[i].phoneNumber << endl;
                    cout << "Email: " << arr[i].email << endl;
                    contact = true;
                }
            }

            if (contact == false)
            {
                cout << "No contacts found in this category." << endl;
            }
        break;

        case 2:
            for (int i = 0; i < size; i++)
            {
                if (arr[i].category == "friends")
                {
                    cout << "\nName: " << arr[i].firstName << endl;
                    cout << "Phone: " << arr[i].phoneNumber << endl;
                    cout << "Email: " << arr[i].email << endl;
                    contact = true;
                }
            }

            if (contact == false)
            {
                cout << "No contacts found in this category." << endl;
            }
            break;

        case 3:
            for (int i = 0; i < size; i++)
            {
                if (arr[i].category == "work")
                {
                    cout << "\nName: " << arr[i].firstName << endl;
                    cout << "Phone: " << arr[i].phoneNumber << endl;
                    cout << "Email: " << arr[i].email << endl;
                    contact = true;
                }
            }

            if (contact == false)
            {
                cout << "No contacts found in this category." << endl;
            }
            break;

        default:
            cout << "Wrong input please try again !! \n";
            break;
        }
    }
    
void show(information arr[], int size)   //show all contacts
{
    if (size == 0) {
        cout << "\nThere are no contacts saved.\nPlease add new contact.\n\n";
        system("pause");
        return;
    }
    else {
        for (int i = 0; i < size; i++)
        {
            cout << "\n" << i + 1 << "-" << "First name : " << arr[i].firstName << "\n  Last name : " << arr[i].lastName << "\n  Phone number : " << arr[i].phoneNumber << "\n  E-mail : " << arr[i].email << "\n  Gender : " << arr[i].gender <<"\n Category : " << arr[i].category << "\n\n";

        }
        system("pause");         //pausing the system to let the user see all contacts
    }
}

         
int main()
{
    int choice;   //menu choices
    string input;
    string line;  //to read the line from numberofcontacts file to save it in the size variable
    int i = 0;    //index of array
    int size = 0; //size of contacts
    fstream num;
    num.open("numberofcontacts.txt");
    if (num.peek() == -1)           //checking if the file is empty
    {
        size = 0;
    }
    else
    {
        getline(num, line);
        size = stoi(line);
    }

    information* arr = new information[1000];   //maximum contacts that can be is saved is 1000
    read_from_file(arr, size);      //getting the contacts from the file to save it in the array
    i = size;
    num.close();
    bool isRunning = true;
    while (isRunning)
    {
        cout << " \n:::::::::::MY CONTACTS APPLICATION:::::::::::\n";
        cout << ":::::::::::MENU:::::::::::\n";
        cout << "1-Add new contact.\n";
        cout << "2-Show contacts.\n";
        cout << "3-Search.\n";
        cout << "4-Edit contact.\n";
        cout << "5-Delete contact.\n";
        cout << "6-Show by filter.\n";
        cout << "7-Exit and save.\n";

        cout << "Write your choice: ";
        cin >> input; //choices from the main menu
        if (input == "1") choice = 1;
        else if (input == "2") choice = 2;
        else if (input == "3") choice = 3;
        else if (input == "4") choice = 4;
        else if (input == "5") choice = 5;
        else if (input == "6") choice = 6;
        else if (input == "7") choice = 7;
        else choice = -1;


        switch (choice)
        {
        case 1:
            add(arr, size, i);
            break;
        case 2:
            show(arr, size);
            break;
        case 3:
            search_contact(arr, size);
            break;
        case 4:
            edit(arr, size);
            break;
        case 5:
            delete_contact(arr, size);
            break;
        case 6:
            filtering(arr, size);
            break;
        case 7:
            cout << "\nNumber of contacts saved : " << size << endl;
            isRunning = false;
            break;
        default:
            cout << "The choice is incorrect.\n";
            break;
        }
    }
    write(arr, size);        //saving the contacts in a file
    delete[] arr;            //deleting the dynamic array from the memory to save memory space
    return 0;
}