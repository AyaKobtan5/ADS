/*==============Tester===================================*
 *                      Tester to the SocialNetwork Class program.                                         *
 *=====================================================*/
#include <iostream>
#include <string>
#include <iostream>
#include "SocialNetwork.h"
using namespace std;

int menu();
/* _________________________________________________________
 *  display a menu for the user
 *  precondition: none
 *  postcondition: the user must enter a valid choice
 * ____________________________________________________________*/

int main()
{
    SocialNetwork network; // Create a SocialNetwork object
    string name1, name2;
    int choice;

    do
    {
        choice = menu();               // Show menu and get user choice
        network.setLastChoice(choice); // Save the last menu choice
        switch (choice)
        {
        case 1:
            // Add a new user
            cin >> network;
            break;
        // Remove a user
        case 2:
            cin >> network;
            break;
        // Add a friendship
        case 3:
            cin >> network;
            break;
        // Remove a friendship
        case 4:
            cin >> network;
            break;
        // Check if two users are friends
        case 5:
            cin >> network;
            break;
        // Find shortest path between two users
        case 6:
            cin >> network;
            break;
        // Display the social network
        case 7:
            cin >> network;
            break;
        // Find shortest path avoiding blacklisted users
        case 8:
            cin >> network;
            break;
        // Recommend friends for a user
        case 9:
            cin >> network;
            break;
        // Exit the program
        case 10:
            cout << "Exiting the program...\n"; // Keep showing the menu until user chooses to exit
            break;
        }

    } while (choice != 10);

    return 0;
}

/*_______________________________________________________________________________
 * Displays a logo and menu with options, and asks the user to select one.
 * It validates the input to make sure it's a number between 1 and 10.
 *
 * Return The valid choice selected by the user.
  _______________________________________________________________________________*/
int menu()
{
    int choice;
    string input;
    bool valid;
    do
    {
        string logo = R"(
     _____            _       _   _   _      _                      _    
    / ____|          (_)     | | | \ | |    | |                    | |   
   | (___   ___   ___ _  __ _| | |  \| | ___| |___      _____  _ __| | __
    \___ \ / _ \ / __| |/ _` | | | . ` |/ _ \ __\ \ /\ / / _ \| '__| |/ /
    ____) | (_) | (__| | (_| | | | |\  |  __/ |_ \ V  V / (_) | |  |   < 
   |_____/ \___/ \___|_|\__,_|_| |_| \_|\___|\__| \_/\_/ \___/|_|  |_|\_\
)";
        cout << logo << "\n"
             << "==========Welcome To Social Network Menu ==========\n"
             << "1  - Add a new user\n"
             << "2  - Remove a user\n"
             << "3  - Add a friendship\n"
             << "4  - Remove a friendship\n"
             << "5  - Check if two users are friends\n"
             << "6  - Find shortest path between two users\n"
             << "7  - Display the social network\n"
             << "8  - Find shortest path avoiding blacklisted users\n"
             << "9  - Recommend friends for a user\n"
             << "10 - Exit\n"
             << "Enter your choice (1-10): ";

        if (!getline(cin, input))
        {
            return 10;
        }

        valid = true;
        // Validate input is not empty and is all digits
        if (input.empty())
        {
            cout << "Invalid input: choice cannot be empty.\n\n";
            valid = false;
        }
        else
        {
            for (char c : input)
            {
                if (c < '0' || c > '9')
                {
                    cout << "Invalid input: only digits allowed.\n\n";
                    valid = false;
                    break;
                }
            }
        }
        // Convert string to int and check range
        if (valid)
        {
            int temp = 0;
            for (char c : input)
                temp = temp * 10 + (c - '0');

            if (temp < 1 || temp > 10)
            {
                cout << "Invalid choice: please enter a number between 1 and 10.\n\n";
                valid = false;
            }
            else
            {
                choice = temp;
            }
        }
    } while (!valid);

    return choice;
}
