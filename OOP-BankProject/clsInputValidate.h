#pragma once
#include <iostream>
#include <string>
#include <limits>
#include "clsDate.h"

using namespace std;

class clsInputValidate
{
public:

    template <typename T>
    static bool IsNumberBetween(T Number, T From, T To)
    {
        return (Number >= From && Number <= To);
    }

    static bool IsNumberBetween(short Number, short From, short To)
    {
        return IsNumberBetween<short>(Number, From, To);
    }

    static bool IsNumberBetween(int Number, int From, int To)
    {
        return IsNumberBetween<int>(Number, From, To);
    }

    static bool IsNumberBetween(float Number, float From, float To)
    {
        return IsNumberBetween<float>(Number, From, To);
    }

    static bool IsNumberBetween(double Number, double From, double To)
    {
        return IsNumberBetween<double>(Number, From, To);
    }

    static bool IsDateBetween(clsDate Date, clsDate From, clsDate To)
    {
        if ((clsDate::IsDate1AfterDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From))
            &&
            (clsDate::IsDate1BeforeDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To)))
        {
            return true;
        }

        if ((clsDate::IsDate1AfterDate2(Date, To) || clsDate::IsDate1EqualDate2(Date, To))
            &&
            (clsDate::IsDate1BeforeDate2(Date, From) || clsDate::IsDate1EqualDate2(Date, From)))
        {
            return true;
        }

        return false;
    }

    template <typename T>
    static T ReadNumber(string ErrorMessage = "Invalid Number, Enter a Valid One!\n")
    {
        T Number;

        while (!(cin >> Number))
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << ErrorMessage;
        }

        return Number;
    }

    static int ReadIntNumber(string ErrorMessage = "Invalid Number, Enter a Valid One!\n")
    {
        return ReadNumber<int>(ErrorMessage);
    }

    static float ReadFloatNumber(string ErrorMessage = "Invalid Number, Enter a Valid One!\n")
    {
        return ReadNumber<float>(ErrorMessage);
    }

    static double ReadDblNumber(string ErrorMessage = "Invalid Number, Enter a Valid One!\n")
    {
        return ReadNumber<double>(ErrorMessage);
    }

    template <typename T>
    static T ReadNumberBetween(T From, T To, string ErrorMessage = "Number is not within range, Enter again:\n")
    {
        T Number = ReadNumber<T>();

        while (!IsNumberBetween<T>(Number, From, To))
        {
            cout << ErrorMessage;
            Number = ReadNumber<T>();
        }

        return Number;
    }

    static int ReadIntNumberBetween(int From, int To, string ErrorMessage = "Number is not within range, Enter again:\n")
    {
        return ReadNumberBetween<int>(From, To, ErrorMessage);
    }

    static short ReadShortNumberBetween(short From, short To, string ErrorMessage = "Number is not within range, Enter again:\n")
    {
        return ReadNumberBetween<short>(From, To, ErrorMessage);
    }

    static double ReadDblNumberBetween(double From, double To, string ErrorMessage = "Number is not within range, Enter again:\n")
    {
        return ReadNumberBetween<double>(From, To, ErrorMessage);
    }

    static bool IsValidDate(clsDate Date)
    {
        return clsDate::IsValidDate(Date);
    }

    static string ReadString()
    {
        string S1 = "";
        getline(cin >> ws, S1);
        return S1;
    }
};