// This is a program that take a value of 80 digit by an array
// two time from the user an add them together.
// 
// Programmer name: Kerv Kervens Paulina
// Program name : Array Digit addition  
// Last update : September 24 2025

#include<iostream>
#include<iomanip>
#include "header.hpp"

using namespace std;


// variable we gonna need
const int SIZE = 80;
char arr_1[SIZE];
char arr_2[SIZE];


int main() {
	printBanner();
	get_first_array();
}

// print banner function
void printBanner() {
	cout << "\t\t\t" << "*****************************************************" << endl;
	cout << "\t\t\t" << "*****" << "\t\t\tKerv Paulina" << "\t\t*****" << endl;
	cout << "\t\t\t" << "*****" << "\t   This program is able to add two " << "\t*****" << endl;
	cout << "\t\t\t" << "*****" << "\t\t sequence of 79 digit" << "\t\t*****" << endl;
	cout << "\t\t\t" << "*****************************************************" << endl;
}

// function that get the first array
void get_first_array() {
	cout << endl;
	cout << "Enter the first digit : ";
	cin >> arr_1;

	// check if the input is a valid long digit
	// and catch the answer in a  boolean variable
	if ((!isValidLongDigit(arr_1, SIZE)))
		get_first_array();
	else if(!is_only_digit(arr_1))
		get_first_array();
	else
		get_second_array();

}


// function that get the second array
void get_second_array() {

	// input to get the digits
	cout << "Enter the second digit : ";
	cin >> arr_2;

	// check if the input is a valid long digit
	// and catch the answer in a  boolean variable
	if ((!isValidLongDigit(arr_2, SIZE)))
		get_second_array();
	else if (!is_only_digit(arr_2))
		get_second_array();
	else
		addition_array(arr_1, arr_2);
}


// function checking if the digit is a valid size digit 
bool isValidLongDigit(char arr[], int required_size) {
	// SIZE includes null terminator, 
	// so max digits = SIZE - 1 == 79
	int arr_size = strlen(arr);		// claculation of number value inside the array

	if (arr_size > required_size - 1) {
		cout << "Sorry, the digit is more than " << SIZE - 1 << " retype again please.." << endl;
		cin.ignore(10000, '\n');		// clean the input
		return false;
	}
	else {
		return true;
	}
			
}


// function to check if the digit is only digit
bool is_only_digit(const char arr[]) {
	for (int i = 0; arr[i] != '\0'; i++) {

		// check each charac inside the array if they are really digit
		if (arr[i] < '0' || arr[i] > '9' || arr[i] == ' ') {
			cout << "Sorry, non-digit found... please retype again please.." << endl;
			cin.ignore(10000, '\n');		// clean the input
			return false;
		}
	}
	return true;		// TRUE if the user only type digit
}



// function to add two arrays representing numbers
void addition_array(char first_arr[], char second_array[]) {

	// save the length of each array
	int len1 = strlen(first_arr);
	int len2 = strlen(second_array);

	// check for the maximum array length
	// to know which array to fill with 0
	const int maxLen = (len1 > len2) ? len1 : len2;

	int carry = 0;

	// use a fixed-size array; SIZE+1 is enough for the carry
	int result[SIZE + 1] = { 0 };

	// add digits from right to left
	for (int i = 0; i < maxLen; i++) {
		int digit1 = (i < len1) ? first_arr[len1 - 1 - i] - '0' : 0;
		int digit2 = (i < len2) ? second_array[len2 - 1 - i] - '0' : 0;

		int sum = digit1 + digit2 + carry;
		result[maxLen - i] = sum % 10;
		carry = sum / 10;
	}
	result[0] = carry;

	cout << "The operation of your two digit is :" << endl;
	cout << setw(maxLen + 2 - 1) << first_arr << endl;
	cout << setw(maxLen + 2 - 1) << second_array << endl;

	// print result
	bool leadingZero = true;
	cout << setw(2);
	for (int i = 0; i <= maxLen; i++) {
		if (leadingZero && result[i] == 0) 
			continue;

		leadingZero = false;
		cout << result[i];
	}

	if (leadingZero) cout << "0"; // if sum is 0
	cout << endl;


	cout << "\n Want you to do another one or exit Y/y : ";
	char do_again;
	cin >> do_again;
	toupper(do_again);
	switch (do_again) {
	case 'Y':
		main();
		break;
	default:
		break;
	}
}


// BOOLEAN function that ask the user yes or no for any action
bool user_choice() {
	
	char decision;

	printBanner();
	
	cout << "Would you like to restart the program Y/N : ";
	cin >> decision;

	switch (decision) {
	case 'y':
	case 'Y':
		return true;
	case 'n':
	case 'N':
		cout << "You really want to exit, if yes press any other key than Y : ";
		cin >> decision;
		if (toupper(decision) != 'Y')
			break;
		else
			return true;
	default:
		cout << "The button typped is incorect, type Y/N...";
		user_choice();
		return false;
	}

}

