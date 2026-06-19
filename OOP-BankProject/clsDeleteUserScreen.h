#pragma once
#include <iostream>
#include "clsScreen.h"
#include "clsInputValidate.h"
#include "clsUser.h"

using namespace std;

class clsDeleteUserScreen : protected clsScreen
{
private:
    static void _PrintUser(clsUser User)
    {
        cout << "\nUser Card:";
        cout << "\n___________________";
        cout << "\nFirstName   : " << User.FirstName;
        cout << "\nLastName    : " << User.LastName;
        cout << "\nFull Name   : " << User.FullName();
        cout << "\nEmail       : " << User.Email;
        cout << "\nPhone       : " << User.Phone;
        cout << "\nUser Name   : " << User.UserName;
        cout << "\nPassword    : " << User.Password;
        cout << "\nPermissions : " << User.Permissions;
        cout << "\n___________________\n";

    }

public:

    static void ShowDeleteUserScreen()
    {
        _DrawScreenHeader("\t\tDelete User Screen");

        string UserName = "";
        cout << "\nPlease Enter Username?";
        UserName = clsInputValidate::ReadString();
        while (!clsUser::IsUserExist(UserName))
        {
            cout << "\nUserName Is Already Used, Choose another one: ";
            UserName = clsInputValidate::ReadString();
        }

        clsUser DelUser = clsUser::Find(UserName);

        _PrintUser(DelUser);

        cout << "\nAre you sure you want to delete this user? y/n?";
        
        char Answer = 'y';
        cin >> Answer;

        if (Answer == 'y' || Answer == 'Y')
        {
            if (DelUser.Delete())
            {
                cout << "\nUser Deleted Successfully :)\n";
                _PrintUser(DelUser);
            }
            else
            {
                cout << "\nError User Was Not Deleted !";
            }
        }
        


    }


};

