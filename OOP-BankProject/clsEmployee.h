#pragma once
#include <iostream>
#include "clsPerson.h";

using namespace std;

class clsEmployee : public clsPerson {
private:
	string _Title;
	string _Department;
	double _Salary;
public:

	clsEmployee(int ID, string FirstName, string LastName, string Email, string Phone, string Title, string Department, double Salary)
		: clsPerson(ID, FirstName, LastName, Email, Phone)
	{
		_Title = Title;
		_Department = Department;
		_Salary = Salary;
	}
	void Settitle(string Title)
	{
		_Title = Title;
	}

	string Title()
	{
		return _Title;
	}

	void SetDepartment(string Department)
	{
		_Department = Department;
	}

	string Department()
	{
		return _Department;
	}

	void SetSalary(double Salary)
	{
		_Salary = Salary;
	}

	double Salary()
	{
		return _Salary;
	}

	void Print()
	{
		//clsPerson::Print();
		cout << "\nInfo:";

		cout << "\n-----------------------------------------";
		cout << "\nID         :" << ID();
		cout << "\nFirstName  :" << FirstName();
		cout << "\nLastName   :" << LastName();
		cout << "\nFullName   :" << FullName();
		cout << "\nEmail      :" << Email();
		cout << "\nPhone      :" << Phone();

		cout << "\nTitle      :" << _Title;
		cout << "\nDepartment :" << _Department;
		cout << "\nSalary     :" << _Salary;
		cout << "\n-----------------------------------------\n";
	}
};
