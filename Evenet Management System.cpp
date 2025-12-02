#include <iostream>
#include <string>
#include <iomanip>
#include <regex>
#include <limits>
#include <cstdlib>  // for system()
#include <fstream>
#include <sstream>
#include <format>
#include <algorithm>
#include <vector>

#define CLASS 3
#define FILE_NAME "registrations.csv"
#define CLASS_COUNT_FILE "classCount.txt"
#define TRANSACTION_COUNT_FILE "transactionCount.txt"

// ============================== PASSWORD ================================
#define PASSWORD "smkwm123"

//=============================== BASE PRICE ===============================
#define STUDENT_BASE_PRICE 10
#define GUEST_BASE_PRICE 30

// =============================== MEAL PREFERENCE ===============================
#define MEAL1 10
#define MEAL2 20
#define MEAL3 0

#define MEAL1_NAME "Vegetarian"
#define MEAL2_NAME "Non-vegetarian"
#define MEAL3_NAME "No meal"

using namespace std;

// =============================== DEFINE STRUCTURE ===============================
struct MealPreference {
	int studentMeal = 0;
	int guestMeals[2] = { 0 };
};

struct SeatSelection {
	int row, column;
};

struct Guest {
	int numOfGuest = 0;
	SeatSelection guestSeats[2] = { 0 }; // store seats for each guest
};

struct Student {
	string name, className, phoneNum, regNum;    // eg. phoneNum = 012-1234567
	Guest guest;
	MealPreference meals;
};

struct Feedback {
	int star = 0;
	string comment;
	string role; // student, guest
};

struct Award {
	string category, awardName, recipientName;
};

struct Payment {
	string paymentMethod;

	//card
	string cardHolderName;
	string cardNumber;
	string cardExpiryDate;
	string cardCvv;

	//online banking
	string bankName;
	string bankAccountNumber;
	string bankAccountType;

	//e-wallet
	string eWalletPhoneNum;

	// receipt generation
	string transactionId;
	string paymentDate;
};

//To save payment record (use for payment report)
struct PaymentRecord {
	string registrationId;
	string transactionId;
	string paymentDate;
	string paymentMethod;
	string amount;
	string studentName;
	string className;
};

// =============================== DECLARATION OF FUNCTION ===============================
void logo();
void startMenu();
int getValidInt(string message, int min, int max);
string toUpper(string s);
void enterContinue();
bool askYesNo(string message);
bool askPassword();

// =============================== REGISTRACTION MODULE ===============================
void registration();
void displayStart(string header, string proceedMsg);
Student getRegInfo(int classRegCount[]);
string getValidName(string msg);
string getPhoneNum();
void initializeClassCount();
void getClassCount(int arr[]);
void storeClassCount(int array[]);

void displayRegistration(Student stud, string msg);
bool infoConfirmation(Student& student, int classRegCount[]);
bool modifyReg(Student& stud, int classRegCount[]);
int changeNameConfirmation();
void modifyClass(Student& stud, int classRegCount[], const string classes[]);

vector<Student> loadFromFile();
void saveToFile(const Student& student);

// =============================== BOOKING MODULE ===============================
int countAvailableSeats(const string& filename); // use in registration module

void initializeGuestSeatFile();
void repairSeatFile();
bool readGuestSeat(Student& stud, char guestSeat[4][5]);
bool selectGuestSeat(Student& stud, char guestSeat[4][5]);
void displayGuestSeat(Student stud, char guestSeat[4][5]);
bool displayCurrentSeat(Student& stud, char guestSeat[4][5]);
void editSeat(Student& stud, char guestSeat[4][5]);
void updateGuestSeat(char guestSeat[4][5]); // store to file

void displayMealSelection(Student& stud);
bool selectMealPreference(Student& stud);
void currentMealPreview(Student& stud);
bool mealConfirmation(Student& stud);
void editMealPreference(Student& stud);

// =============================== PAYMENT MODULE ===============================
int getMealPrice(int mealChoice);

double calculateStudentMealPrice(Student stud);
double calculateGuestBasePrice(Student stud);
double calculateGuestMealPrice(Student stud);
double calculateTotal(Student stud);

string identifyStudentMeal(Student stud);
string identifyGuestMeal(Student stud, int guestIndex);

bool processPayment(Payment& payment, Student& stud);
void displayPaymentSummary(Student stud);

bool processOnlineBanking(Payment& payment);
bool processCardPayment(Payment& payment);
bool processEWalletPayment(Payment& payment);
bool getConfirmation();

void generateReceipt(Payment payment, Student stud);

void initializeTransactionCount();
int getTransactionCount();
void storeTransactionCount(int count);
string generateTransactionId(int& transactionNumberOut);
string getCurrentDateTime();

// ============================== REPORT MODULE ==================================
void reportMenu();
void registrationReport();
void feedbackReport();
void awardReport();
void paymentReport();

void reportLogo(); // used to display ascii report logo
vector<PaymentRecord> loadPaymentRecords();

// ============================== AWARD MODULE ==================================
void awardMenu();
void assignAward();
void editAward();
void deleteAward();
void viewAward();
void displayCategory();							// display category table to prompt user input

vector<Award> readAwards();						// load award.txt file
void saveAwards(const vector<Award>& awards);	// load file
vector<string> getValidCategories();			// get the category that is valid one, use vector function to return function
void awardLogo();								// to display ascii award logo

// =============================== FEEDBACK MODULE ===============================
void feedbackMenu();

string feedbackRoleSelection();
int feedbackStarRating();
string feedbackComment();

bool inputFeedback(Feedback& fb);
void inputFeedbackPreview(Feedback& fb);
bool inputFeedbackConfirmation(Feedback& fb);
void editFeedback(Feedback& fb);
bool cancelFeedback(Feedback& fb);
void saveFeedback(const vector<Feedback>& feedbackList, const string& fileName);

void readFeedback(const string& fileName);
vector<Feedback> loadFeedback(const string& fileName);

void updateFeedback(const string& fileName);
Feedback updateExistingFeedback(Feedback existingFb, int number);
void overwriteFeedback(vector<Feedback> feedbackList, string fileName);

void deleteFeedback(const string& fileName);

void filterFeedback(const string& fileName);
void filterRole(vector<Feedback> feedbackList);
void filterStar(vector<Feedback> feedbackList);

// =============================== HELPER FUNCTION ===============================
void logo() {
	system("cls");  // clear screen

	cout << "       _.-'`'-._" << endl;
	cout << "    .-'    _    '-.	 ___  __  __  _  __ __      __ _    _  _   ___  ___    _      __  __    _      _  _   _ " << endl;
	cout << "     `-.__  `\\_.-'	/ __||  \\/  || |/ / \\ \\    / //_\\  | \\| | / __|/ __|  /_\\    |  \\/  |  /_\\  _ | || | | |" << endl;
	cout << "       |  `-``\\|	\\__ \\| |\\/| || ' <   \\ \\/\\/ // _ \\ | .` || (_ |\\__ \\ / _ \\   | |\\/| | / _ \\| || || |_| |" << endl;
	cout << "       `-.....-A	|___/|_|  |_||_|\\_\\   \\_/\\_//_/ \\_\\|_|\\_| \\___||___//_/ \\_\\  |_|  |_|/_/ \\_\\\\__/  \\___/ " << endl;
	cout << "               #" << endl;
	cout << "               #" << endl;
}

void startMenu() {

	bool running = true;
	int input;

	do {
		logo();
		cout << "\nWelcome to SMK Wangsa Maju graduation ceremony 2025 registration portal. \n\n";
		cout << "1. Register for Graduation Ceremony\n";
		cout << "2. Feedback\n";
		cout << "3. Award assignment\n";
		cout << "4. Report\n";
		cout << "5. Exit\n";

		input = getValidInt("Enter your option: ", 1, 5);

		switch (input) {
		case 1:
			// call register module
			registration();
			break;
		case 2:
			// call feedback module
			feedbackMenu();
			break;
		case 3: {
			if (askPassword()) {
				cout << "\nCorrect password. Going to award page...";
				cin.ignore();
				enterContinue();
				awardMenu();
			}
			else {
				cin.ignore();
				enterContinue();
			}
			break;
		}
		case 4: {
			if (askPassword()) {
				cout << "\nCorrect password. Going to report page...";
				cin.ignore();
				enterContinue();
				reportMenu();
			}
			else {
				cin.ignore();
				enterContinue();
			}
			break;
		}
		case 5:
			running = false;
		}

	} while (running == true);
}

int getValidInt(string message, int min, int max) {

	string input;
	int number;

	cout << message;

	// check got leftover \n or not
	if (cin.peek() == '\n') {
		cin.ignore();
	}

	while (true) {
		getline(cin, input);

		// check is input empty
		if (input.empty()) {
			cout << "Invalid input. Please enter integer number (" << min << "-" << max << "): ";
			continue;
		}

		stringstream ss(input);

		// take int from ss stream, and check end of file
		if (ss >> number && ss.eof()) {

			if (number >= min && number <= max) {
				return number;
			}
			else {
				cout << "Invalid input. Please enter integer number (" << min << "-" << max << "): ";
			}
		}
		else {    // when it is not end of file or cannot get integer
			cout << "Invalid input. Please enter integer number (" << min << "-" << max << "): ";
		}
	}
}

string toUpper(string s) {
	transform(s.begin(), s.end(), s.begin(), ::toupper);
	return s;
}

void enterContinue() {
	cout << "\nPress Enter to continue...";
	cin.get();
}

bool askYesNo(string message) {
	char input;
	while (true) {
		cout << message;
		cin >> input;
		input = toupper(input);
		cin.ignore();

		if (input == 'Y') {
			return true;
		}
		else if (input == 'N') {
			return false;
		}
		else {
			cout << "Invalid input, please enter only Y or N.\n";
		}
	}
}

bool askPassword() {
	string password;
	cout << "\nThis page is only allow authorized admin to enter..." << endl;

	cout << "Please enter password: ";
	cin >> password;

	if (password == PASSWORD) {
		return true;
	}
	else {
		cout << "\nIncorrect password!, going back to main page...";
		return false;
	}

}

// =============================== REGISTRACTION MODULE ===============================
void registration() {
	Student student;
	Payment payment;
	char guestSeat[4][5];
	int classRegCount[CLASS];
	int input;


	displayStart("Welcome to our registration page! ", "Start");

	input = getValidInt("Enter your option: ", 1, 2);

	if (input == 1) {
		return;
	}

	student = getRegInfo(classRegCount);

	// confirm the information
	if (!infoConfirmation(student, classRegCount)) {
		cout << "\nRegistration cancelled successfully" << endl;
		cout << "Press Enter to return main menu...";
		cin.get();
		return;
	}

	// guest seat selection
	if (student.guest.numOfGuest > 0) {
		if (!readGuestSeat(student, guestSeat)) {
			cout << "\nRegistration cancelled successfully." << endl;
			cout << "Press Enter to return to main menu...";
			cin.get();
			return;
		}
	}

	if (!selectMealPreference(student)) {
		cout << "\nRegistration cancelled successfully." << endl;
		cout << "Press Enter to return to main menu...";
		cin.get();
		return;
	}

	if (!processPayment(payment, student)) {
		cout << "Registration cancelled successfully. " << endl;
		cout << "Press Enter to return to main menu...";
		cin.get();
		return;
	}

	saveToFile(student);
	storeClassCount(classRegCount);

	updateGuestSeat(guestSeat);

	system("cls");
	cout << "Registration completed successfully! Please check your registration details below.\n\n" << endl;
	displayRegistration(student, "Final Registration Details:\n====================================");

	// display guest seat
	if (student.guest.numOfGuest > 0) {
		cout << "Guest seat: " << endl;
		for (int i = 0; i < student.guest.numOfGuest; i++) {
			cout << "Guest " << i + 1 << " seat: Row" << student.guest.guestSeats[i].row
				<< ", Column " << student.guest.guestSeats[i].column << endl;
		}
	}

	// display student meal and guest meal
	cout << "\nMeal Preference: " << endl;
	cout << "Student: " << identifyStudentMeal(student) << endl;
	if (student.guest.numOfGuest > 0) {
		for (int i = 0; i < student.guest.numOfGuest; i++) {
			cout << "Guest " << i + 1 << ": " << identifyGuestMeal(student, i) << endl;
		}
	}

	cout << "----------------------------------------------------------------\n";
	cout << "\nThank you for registering! See you at the graduation ceremony!" << endl;
	enterContinue();

}

void displayStart(string header, string proceedMsg) {
	system("cls");
	cout << "       _.-'`'-._                    _                          " << endl;
	cout << "    .-'    _    '-.   __      _____| | ___ ___  _ __ ___   ___ " << endl;
	cout << "     `-.__  `\\_.-'    \\ \\ /\\ / / _ \\ |/ __/ _ \\| '_ ` _ \\ / _ \\" << endl;
	cout << "       |  `-``\\|       \\ V  V /  __/ | (_| (_) | | | | | |  __/" << endl;
	cout << "       `-.....-A        \\_/\\_/ \\___|_|\\___\\___/|_| |_| |_|\\___|" << endl;
	cout << "               #                                                " << endl;
	cout << "               #       " << endl;
	cout << endl << header << endl;
	cout << "==================================\n" << endl;
	cout << "[1] Back\t\t [2] " << proceedMsg << "!\n";
}

Student getRegInfo(int classRegCount[]) {
	Student student;
	string classes[CLASS] = { "Alpha", "Beta", "Gamma" };
	string fileName;

	// get the number of registration for each class 
	getClassCount(classRegCount);

	int input;

	// get student name
	student.name = getValidName("\nEnter your name: ");

	// display available classes option
	cout << "\nClasses: \n";
	for (int i = 0; i < CLASS; i++) {
		cout << i + 1 << ". " << classes[i] << endl;
	}

	input = getValidInt("Select your class: ", 1, 3);
	student.className = classes[input - 1];

	string phoneNum = getPhoneNum();
	student.phoneNum = phoneNum;

	classRegCount[input - 1]++;
	student.regNum = student.className.substr(0, 1) + to_string(classRegCount[input - 1]);

	student.guest.numOfGuest = getValidInt("Number of accompanying guests (max 2) : ", 0, 2);

	if (student.guest.numOfGuest > 0) {
		int availableSeats = countAvailableSeats("guestSeatArrangement.txt");

		while (student.guest.numOfGuest > availableSeats) {
			cout << "Not enough available seats! Only " << availableSeats << " seats left for guests. " << endl;
			student.guest.numOfGuest = getValidInt("Enter a smaller number of guests (max 2): ", 0, 2);
		}
	}

	return student;
}

string getValidName(string msg) {
	string name;

	cout << msg;
	getline(cin, name);

	// trim white space (leading and trailing)
	name.erase(0, name.find_first_not_of(" \t\n\r"));
	name.erase(name.find_last_not_of(" \t\n\r") + 1);

	while (name.empty()) {
		cout << "Name cannot be empty. Please enter your name: ";
		getline(cin, name);

		name.erase(0, name.find_first_not_of(" \t\n\r"));
		name.erase(name.find_last_not_of(" \t\n\r") + 1);
	}
	return name;
}

string getPhoneNum() {

	string phoneNum;
	cout << "\nContact number (eg. 012-2345567): ";
	cin >> phoneNum;

	regex validPattern("01[0-9]-\\d{7,8}");

	while (!regex_match(phoneNum, validPattern)) {
		cout << "Your contact number format is not valid.\nPlease enter the correct format (eg. 012-2345567): ";
		cin >> phoneNum;
	}

	return phoneNum;
}

void initializeClassCount() {
	ifstream checkFile(CLASS_COUNT_FILE);

	// if file not exist, create it with zeros
	if (!checkFile) {
		checkFile.close();
		int zeroArray[CLASS] = { 0 };
		storeClassCount(zeroArray);

	}
	else {
		checkFile.close();
	}
}

void getClassCount(int arr[]) {

	ifstream file(CLASS_COUNT_FILE);

	if (file.is_open()) {

		// read array in file
		for (int i = 0; i < CLASS; i++) {
			if (!(file >> arr[i])) {

				// if reading fail, initialize to 0
				arr[i] = 0;
			}
		}
		file.close();

		cout << endl;

	}
	else {
		cout << "Error opening file for reading, Initializing with zeros." << endl;
		// Initialize all to zero if file can't be read
		for (int i = 0; i < CLASS; i++) {
			arr[i] = 0;
		}
	}
}

void storeClassCount(int array[]) {
	ofstream file(CLASS_COUNT_FILE);

	if (file.is_open()) {

		for (int i = 0; i < CLASS; i++) {
			file << array[i];

			if (i < CLASS - 1)
				file << " ";		// add space between number
		}
		file << endl;
		file.close();

		cout << endl;
	}
	else {
		cout << "Error opening file for writing" << endl;
	}
}

void displayRegistration(Student stud, string msg) {
	cout << msg << "\n\n";
	cout << "Register no.: " << stud.regNum << endl;
	cout << "Student name: " << toUpper(stud.name) << endl;
	cout << "Class: " << stud.className << endl;
	cout << "Phone number: " << stud.phoneNum << endl;
	cout << "Your seat number will be same as your register number: " << stud.regNum << endl;
	cout << "\nGuest information: " << endl;
	cout << "Number of accompanying guest: " << stud.guest.numOfGuest << endl;

}

bool infoConfirmation(Student& student, int classRegCount[]) {
	int choice;

	do {
		system("cls");
		displayRegistration(student, "Registration Preview\n==========================");

		cout << "\n\n--------------------------------------------------";
		cout << "\n[1] Confirm    [2] Edit    [3] Cancel Registration\n" << endl;
		choice = getValidInt("Enter your option: ", 1, 3);

		switch (choice) {
		case 1: {
			cout << "\nInformation confirmed." << endl;
			enterContinue();
			return true;
		}
		case 2: {
			// call modify
			bool modifyResult = modifyReg(student, classRegCount);
			if (!modifyResult) {
				return false;  // user cancel during modification
			}
			break;             // if modification confirm, continue
		}
		case 3:
			if (askYesNo("Are you confirm to cancel registration? (Y/N): ")) {
				return false;
			}
			else {
				break;
			}
		}
	} while (true);  // loop unless user type confirm, cancel, or cancel registration during the modification 

}

bool modifyReg(Student& stud, int classRegCount[]) {
	int choice;
	string classes[CLASS] = { "Alpha", "Beta", "Gamma" };

	do {
		system("cls");
		displayRegistration(stud, "Your current registration: \n===========================");

		cout << "\n------------------------------------------------------------------------\n";
		cout << "Registration modify: " << endl;
		cout << "What would you like to edit? " << endl;
		cout << "1. Name" << endl;
		cout << "2. Class" << endl;
		cout << "3. Phone number" << endl;
		cout << "4. Number of guests" << endl;
		cout << "5. Finish modifications" << endl;
		cout << "6. Cancel registration" << endl;

		choice = getValidInt("Enter choice: ", 1, 6);

		switch (choice) {
		case 1: {
			cout << "\nCurrent name: " << toUpper(stud.name) << endl;

			int confirm = changeNameConfirmation();

			switch (confirm) {
			case 1: {
				stud.name = getValidName("\nEnter new name :");

				cout << "\nName successfully updated!\n";
				enterContinue();
				break;
			}
			case 2: {
				cout << "Name modification cancelled. Press Enter to continue...";
				cin.get();
				break;
			}
			}
			break;
		}
		case 2:
			modifyClass(stud, classRegCount, classes);
			break;
		case 3: {
			cout << "\nCurrent phone number: " << stud.phoneNum << endl;
			cout << "New phone number: \n";
			stud.phoneNum = getPhoneNum();
			cin.ignore();

			cout << "Phone number successfully updated!\n";
			enterContinue();
			break;
		}
		case 4: {
			cout << "\nCurrent guests: " << stud.guest.numOfGuest << endl;
			stud.guest.numOfGuest = getValidInt("New number of guests (max 2) : ", 0, 2);

			if (stud.guest.numOfGuest > 0) {
				int availableSeats = countAvailableSeats("guestSeatArrangement.txt");

				while (stud.guest.numOfGuest > availableSeats) {
					cout << "Not enough available seats! Only " << availableSeats << " seats left for guests. " << endl;
					stud.guest.numOfGuest = getValidInt("Enter a smaller number of guests (max 2): ", 0, 2);
				}
			}

			cout << "Number of guests updated successfully!" << endl;
			enterContinue();
			break;
		}
		case 5: {
			cout << "\nModification completed" << endl;
			enterContinue();
			return true;
		}
		case 6:
			if (askYesNo("Are you confirm to cancel registration? (Y/N): ")) {
				return false;
			}
			else {
				break;
			}
		}
	} while (true);
}

int changeNameConfirmation() {
	cout << "\n-----------------------------" << endl;
	cout << "Are you sure to change your name? \n";
	cout << "\n[1] Change Name    [2] Cancel\n";
	int input = getValidInt("Enter your choice: ", 1, 2);

	return input;
}

void modifyClass(Student& stud, int classRegCount[], const string classes[]) {
	cout << "\nCurrent class: " << stud.className << endl;
	cout << "Current registration number: " << stud.regNum << endl;

	cout << "\nAvailable classes: " << endl;
	for (int i = 0; i < CLASS; i++) {
		cout << i + 1 << ". " << classes[i] << endl;
	}

	int newClassChoice = getValidInt("Select new class: ", 1, CLASS);
	string newClassName = classes[newClassChoice - 1];

	// check select same class
	if (newClassName == stud.className) {
		cout << "You selected the same class. No changes made." << endl;
		cout << "\nPress Enter to continue...";
		cin.get();
		return;
	}

	// find old class index used to decrease count for old class
	int oldClassIndex = -1;
	for (int i = 0; i < CLASS; i++) {
		if (classes[i] == stud.className) {
			oldClassIndex = i;
			break;
		}
	}

	// update the classRegCount
	if (oldClassIndex != -1) {
		classRegCount[oldClassIndex]--;
	}
	classRegCount[newClassChoice - 1]++;

	string oldRegNum = stud.regNum;
	stud.className = newClassName;
	stud.regNum = newClassName.substr(0, 1) + to_string(classRegCount[newClassChoice - 1]);

	cout << "\nClass name successfully updated!" << endl;
	enterContinue();
}

vector<Student> loadFromFile() {
	vector<Student> students;
	ifstream file;
	file.open(FILE_NAME);
	string line;

	if (file.is_open()) {
		while (getline(file, line)) {

			// Skip empty line and those line only got white space character
			if (line.empty() || line.find_first_not_of(" \t\n\r") == string::npos) {
				continue;
			}

			stringstream ss(line);
			Student student;
			string temp;
			string rowStr, colStr;

			// note: getline(ss, temp)) : store the string of number of guest temporary
			// check can we read all data we want
			if (getline(ss, student.regNum, ',') &&
				getline(ss, student.name, ',') &&
				getline(ss, student.className, ',') &&
				getline(ss, student.phoneNum, ',') &&
				getline(ss, temp, ',')) {

				if (!temp.empty()) {
					try {
						student.guest.numOfGuest = stoi(temp);    // change temp from string to int
					}
					catch (const std::invalid_argument& e) {     // if temp got string that cannot convert to int (eg. abc)
						student.guest.numOfGuest = 0;
					}
					catch (const std::out_of_range& e) {         // if the number is too big
						student.guest.numOfGuest = 0;
					}
				}
				else {
					student.guest.numOfGuest = 0;    // if temp is empty
				}

				// Read guest seats with try-catch
				if (student.guest.numOfGuest > 0) {
					for (int i = 0; i < student.guest.numOfGuest; i++) {
						if (getline(ss, rowStr, ',') && getline(ss, colStr, ',')) {
							try {
								student.guest.guestSeats[i].row = stoi(rowStr);
							}
							catch (const std::invalid_argument& e) {
								student.guest.guestSeats[i].row = 0; // Default value on error
							}
							catch (const std::out_of_range& e) {
								student.guest.guestSeats[i].row = 0; // Default value on error
							}

							try {
								student.guest.guestSeats[i].column = stoi(colStr);
							}
							catch (const std::invalid_argument& e) {
								student.guest.guestSeats[i].column = 0; // Default value on error
							}
							catch (const std::out_of_range& e) {
								student.guest.guestSeats[i].column = 0; // Default value on error
							}
						}
					}
				}

				students.push_back(student);
			}
		}
		file.close();
	}
	return students;
}

void saveToFile(const Student& student) {
	ofstream file;
	file.open(FILE_NAME, ios::app);    // open in append mode

	if (file.is_open()) {
		file << student.regNum << ","
			<< student.name << ","
			<< student.className << ","
			<< student.phoneNum << ","
			<< student.guest.numOfGuest << ",";

		//save guest seat
		for (int i = 0; i < student.guest.numOfGuest; i++) {
			file << student.guest.guestSeats[i].row << ","
				<< student.guest.guestSeats[i].column;
			if (i < student.guest.numOfGuest - 1) { // to avoid extra comma
				file << ",";
			}
		}
		file << endl;
		file.close();
	}
	else {
		cout << "Error, Unable to save registration data." << endl;
	}
}


// =============================== BOOKING MODULE =====================================
int countAvailableSeats(const string& filename) {
	ifstream guestFile(filename);
	if (!guestFile.is_open()) {
		cout << "Error: Cannot open seat arrangement file." << endl;
		return 0;
	}

	int count = 0;
	char seat;
	while (guestFile >> seat) {
		if (seat == 'O') {
			count++;
		}
	}

	guestFile.close();
	return count;
}

void initializeGuestSeatFile() {
	ifstream checkFile("guestSeatArrangement.txt");

	if (!checkFile) { // if file doesn't exist, creat it with default values
		checkFile.close(); // close the failed attempt

		ofstream guestFile("guestSeatArrangement.txt");
		if (guestFile.is_open()) {
			for (int i = 0; i < 4; i++) {
				for (int j = 0; j < 5; j++) {
					guestFile << "O ";
				}
				guestFile << endl;
			}
			guestFile.close();
		}
	}
	else {
		checkFile.close();
	}
}

void repairSeatFile() {
	char guestSeat[4][5];
	ifstream guestFile("guestSeatArrangement.txt");

	if (guestFile.is_open()) {
		for (int i = 0; i < 4; i++) {
			for (int j = 0; j < 5; j++) {
				guestFile >> guestSeat[i][j];

				if (guestSeat[i][j] != 'O' && guestSeat[i][j] != 'X') {
					guestSeat[i][j] = 'O';
				}
			}
		}
	}
	guestFile.close();
}

bool readGuestSeat(Student& stud, char guestSeat[4][5]) {

	ifstream guestFile("guestSeatArrangement.txt");

	if (!guestFile.is_open()) {
		cout << "Error: Cannot open seat arrangement file. " << endl;
		return false;
	}

	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 5; j++) {
			guestFile >> guestSeat[i][j];

			if (guestSeat[i][j] != 'O' && guestSeat[i][j] != 'X') {
				guestSeat[i][j] = 'O'; // Reset to available
			}
		}
	}
	guestFile.close();

	return selectGuestSeat(stud, guestSeat);
}

bool selectGuestSeat(Student& stud, char guestSeat[4][5]) {
	int rowInput, columnInput;
	system("cls");
	for (int i = 0; i < stud.guest.numOfGuest; i++) {
		bool booked = false;

		cout << endl;
		cout << "--- Selecting seat for Guest " << i + 1 << " ---\n\n";
		displayGuestSeat(stud, guestSeat);

		while (!booked) {
			// seat selection
			while (true) {
				cout << endl;
				cout << "Please select the guest seat (O = Available, X = Unavailable)" << endl;

				rowInput = getValidInt("Row(1-4): ", 1, 4);
				columnInput = getValidInt("Column(1-5): ", 1, 5);

				if (guestSeat[rowInput - 1][columnInput - 1] == 'X') {
					cout << "Seat has already been booked! Please select another seat." << endl;
					continue;
				}

				bool isTaken = false;
				for (int j = 0; j < i; j++) {
					if (stud.guest.guestSeats[j].row == rowInput && stud.guest.guestSeats[j].column == columnInput) {
						isTaken = true;
						break;
					}
				}

				if (isTaken) {
					cout << "This seat has already been chosen by another guest, please select another seat." << endl;
					continue;
				}

				stud.guest.guestSeats[i] = { rowInput, columnInput };
				booked = true;
				break;
			}
		}
	}
	return displayCurrentSeat(stud, guestSeat);
}

void displayGuestSeat(Student stud, char guestSeat[4][5]) {
	string row = format("{:>6}{:>4} {:>3} {:>3} {:>3} {:>3}", "", "1", "2", "3", "4", "5");
	cout << row << endl;
	for (int i = 0; i < 4; i++) {
		cout << right << setw(7) << i + 1 << " ";
		for (int j = 0; j < 5; j++) {
			cout << "[" << guestSeat[i][j] << "]" << " ";
		}
		cout << endl;
	}
}

bool displayCurrentSeat(Student& stud, char guestSeat[4][5]) {
	bool confirmed = false;

	while (!confirmed) {
		system("cls");
		displayGuestSeat(stud, guestSeat);
		cout << "\n--- CURRENT SELECTED SEAT ---\n" << endl;
		for (int i = 0; i < stud.guest.numOfGuest; i++) {
			cout << "Guest " << i + 1 << ":\nRow " << stud.guest.guestSeats[i].row << ", Column " << stud.guest.guestSeats[i].column << endl;
		}

		cout << "\n----------------------------------------------------" << endl;
		cout << "[1] Confirm    [2] Edit    [3] Cancel Registration" << endl;
		int choice = getValidInt("Please enter choice: ", 1, 3);

		if (choice == 1) {
			for (int i = 0; i < stud.guest.numOfGuest; i++) {
				guestSeat[stud.guest.guestSeats[i].row - 1][stud.guest.guestSeats[i].column - 1] = 'X';
			}
			cout << "\nSeats confirmed!" << endl;
			confirmed = true;
			enterContinue();
			return true;
		}
		else if (choice == 2) {
			editSeat(stud, guestSeat);
			enterContinue();
		}
		else if (choice == 3) {
			if (askYesNo("Are you confirm you want to cancel registration(Y/N): ")) {
				return false; // cancellation
			}
		}
	}
	return true;
}

void editSeat(Student& stud, char guestSeat[4][5]) {
	int guestNo;
	int newRow, newColumn;

	guestNo = getValidInt("\nWhich guest seat do you want to edit: ", 1, stud.guest.numOfGuest);
	bool validEdit = false;
	while (!validEdit) {
		newRow = getValidInt("Row (1-4): ", 1, 4);
		newColumn = getValidInt("Column (1-5): ", 1, 5);

		if (guestSeat[newRow - 1][newColumn - 1] == 'X') {
			cout << "Seat has already been booked! Please select another seat.\n" << endl;
			continue;
		}

		bool duplicate = false;
		for (int j = 0; j < stud.guest.numOfGuest; j++) {
			/*
			let say guest 2 is editing
			guestNo = 2
			0 != (2-1)
			*/
			if (j != guestNo - 1 && stud.guest.guestSeats[j].row == newRow && stud.guest.guestSeats[j].column == newColumn) {
				duplicate = true;
				break;
			}
		}

		if (duplicate) {
			cout << "This seat has already been chose by another guest! Please select another.\n" << endl;
			continue;
		}

		stud.guest.guestSeats[guestNo - 1] = { newRow,newColumn };
		validEdit = true;
	}
}

void updateGuestSeat(char guestSeat[4][5]) {
	ofstream guestFile("guestSeatArrangement.txt");

	if (!guestFile.is_open()) {
		cout << "Error: Cannot open seat arrangement file for writing!" << endl;
		return;
	}

	for (int i = 0; i < 4; i++) {
		for (int j = 0; j < 5; j++) {

			if (guestSeat[i][j] == 'O' || guestSeat[i][j] == 'X') {
				guestFile << guestSeat[i][j] << " ";
			}
			else {
				// Reset to available seat if found out invalid character
				guestFile << "O ";
				guestSeat[i][j] = 'O';
			}

		}
		guestFile << endl;
	}
	guestFile.close();
}

void displayMealSelection(Student& stud) {
	cout << "Meal Preference         " << endl;
	cout << "========================" << endl;
	cout << "1. " << left << setw(16) << MEAL1_NAME << " RM10" << endl;
	cout << "2. " << left << setw(16) << MEAL2_NAME << " RM20" << endl;
	cout << "3. " << left << setw(16) << MEAL3_NAME << " RM0" << endl << endl;
}

bool selectMealPreference(Student& stud) {
	system("cls");
	displayMealSelection(stud);

	// student meals
	stud.meals.studentMeal = getValidInt("Please select your meal preference:", 1, 3);

	// guest meals
	if (stud.guest.numOfGuest > 0) {
		for (int i = 0; i < stud.guest.numOfGuest; i++) {
			string msg = "Please select meal preference for guest " + to_string(i + 1) + ": ";
			stud.meals.guestMeals[i] = getValidInt(msg, 1, 3);
		}
	}
	return mealConfirmation(stud);
}

void currentMealPreview(Student& stud) {
	system("cls");
	cout << "MEAL SELECTION PREVIEW" << endl;
	cout << "======================" << endl;
	cout << "\nYour current meal selection: " << endl;
	cout << "Student: " << identifyStudentMeal(stud) << endl;
	for (int i = 0; i < stud.guest.numOfGuest; i++) {
		cout << "Guest " << i + 1 << ": " << identifyGuestMeal(stud, i) << endl;
	}
}

bool mealConfirmation(Student& stud) {
	int choice;

	do {
		currentMealPreview(stud);
		cout << "\n----------------------------------------------------";
		cout << "\n[1] Confirm    [2] Edit    [3] Cancel Registration" << endl;
		choice = getValidInt("Enter your option: ", 1, 3);

		switch (choice) {
		case 1:
			cout << "\nMeal confirmed." << endl;
			enterContinue();
			return true; // success
		case 2:
			editMealPreference(stud);
			break;
		case 3:
			if (askYesNo("Are you confirm you want to cancel registration(Y/N): ")) {
				return false;
			}
			else {
				cout << "Registration not cancelled. Continuing..." << endl;
				enterContinue();
				system("cls");
				break;
			}
		}
	} while (choice == 2 || choice == 3);

	return true;
}

void editMealPreference(Student& stud) {
	int choice;
	int maxChoice = 2 + stud.guest.numOfGuest;
	int guestIndex;

	do {
		currentMealPreview(stud);

		cout << "\nWho would you like to edit? " << endl;
		cout << "1. Student " << endl;
		for (int i = 0; i < stud.guest.numOfGuest; i++) {
			cout << i + 2 << ". Guest " << i + 1 << endl;
		}
		cout << maxChoice << ". Back to confirmation" << endl;

		choice = getValidInt("Enter your choice: ", 1, maxChoice);

		if (choice == maxChoice) {
			return; // back to confirmation
		}
		else if (choice == 1) {
			cout << "\nEditing Student meal:\n " << endl;
			displayMealSelection(stud);
			stud.meals.studentMeal = getValidInt("Select new meal preference: ", 1, 3);
		}
		else {
			guestIndex = choice - 2; // 3-2 or 2-1

			// edit guest meal (possible number is 2 & 3 only)
			cout << "\nEditing Guest " << guestIndex + 1 << " meal:\n " << endl;
			displayMealSelection(stud);
			stud.meals.guestMeals[guestIndex] = getValidInt("Select new meal preference: ", 1, 3);
		}

		cout << "\nMeal updated successfully! " << endl;
		enterContinue();

	} while (true); // keep loading until user chooses "Back"
}

// ============================== PAYMENT MODULE =======================================
int getMealPrice(int mealChoice) {
	switch (mealChoice) {
	case 1: return MEAL1;
	case 2: return MEAL2;
	case 3: return MEAL3;
	default: return 0;
	}
}

double calculateStudentMealPrice(Student stud) {
	return getMealPrice(stud.meals.studentMeal);
}

double calculateGuestBasePrice(Student stud) {
	return stud.guest.numOfGuest * GUEST_BASE_PRICE;
}

double calculateGuestMealPrice(Student stud) {
	double totalGuestMealPrice = 0.0;
	for (int i = 0; i < stud.guest.numOfGuest; i++) {
		totalGuestMealPrice += getMealPrice(stud.meals.guestMeals[i]);
	}
	return totalGuestMealPrice;
}

double calculateTotal(Student stud) {
	double total = 0.0;
	total += STUDENT_BASE_PRICE + calculateStudentMealPrice(stud) + calculateGuestBasePrice(stud) + calculateGuestMealPrice(stud);
	return total;
}

string identifyStudentMeal(Student stud) {
	string meal;

	switch (stud.meals.studentMeal) {
	case 1:
		meal = MEAL1_NAME;
		break;
	case 2:
		meal = MEAL2_NAME;
		break;
	case 3:
		meal = MEAL3_NAME;
		break;
	}
	return meal;
}

string identifyGuestMeal(Student stud, int guestIndex) {
	string meal;

	switch (stud.meals.guestMeals[guestIndex]) {
	case 1:
		meal = MEAL1_NAME;
		break;
	case 2:
		meal = MEAL2_NAME;
		break;
	case 3:
		meal = MEAL3_NAME;
		break;
	default:
		meal = "Unknown";
	}
	return meal;
}

bool processPayment(Payment& payment, Student& stud) {
	int newTransactionNumber;

	system("cls");

	while (true) {
		cout << setw(30) << "PAYMENT PROCESSING" << endl;
		cout << string(45, '=') << endl;

		displayPaymentSummary(stud);

		cout << "\nPayment Methods:" << endl;
		cout << "1. Online Banking (FPX)" << endl;
		cout << "2. Debit/Credit Card" << endl;
		cout << "3. Touch 'n Go eWallet" << endl;
		cout << "4. Cancel Registration" << endl;
		int paymentChoice = getValidInt("Enter your choice (1-4): ", 1, 4);

		bool payment_confirmed = false;
		try {
			if (paymentChoice == 1) {
				payment.paymentMethod = "Online Banking (FPX)";
				payment_confirmed = processOnlineBanking(payment);
			}
			else if (paymentChoice == 2) {
				payment.paymentMethod = "Debit/Credit Card";
				payment_confirmed = processCardPayment(payment);
			}
			else if (paymentChoice == 3) {
				payment.paymentMethod = "Touch 'n Go eWallet";
				payment_confirmed = processEWalletPayment(payment);
			}
			else if (paymentChoice == 4) {
				if (askYesNo("Are you confirm you want to cancel registration(Y/N): ")) {
					return false;
				}
				else {
					cout << "Registration not cancelled. Continuing..." << endl;
					enterContinue();
					system("cls");
					continue;
				}
			}
		}
		catch (const runtime_error& e) {
			return false; // return false when registration is cancelled
		}

		if (payment_confirmed) {
			payment.transactionId = generateTransactionId(newTransactionNumber);
			payment.paymentDate = getCurrentDateTime();

			system("cls");
			cout << string(45, '=') << endl;
			cout << setw(23) << "PAYMENT SUCCESSFUL!" << endl;
			cout << string(45, '=') << endl;

			generateReceipt(payment, stud);
			storeTransactionCount(newTransactionNumber);
			return true;
		}
		else {
			cout << "\nPayment cancelled. Please select a payment method again." << endl;
		}
	}
}

void displayPaymentSummary(Student stud) {
	cout << "\n" << string(45, '-') << endl;
	cout << setw(32) << "Payment Summary" << endl;
	cout << string(45, '-') << endl;
	cout << left << setw(25) << "Registration ID" << ": " << stud.regNum << endl;
	cout << left << setw(25) << "Total number of attendees: " << (1 + stud.guest.numOfGuest) << endl;

	cout << string(45, '-') << endl;
	cout << "\nHead of Charge:" << endl;
	cout << left << setw(41) << "Student:" << "RM" << right << STUDENT_BASE_PRICE << endl;
	cout << left << setw(38) << "Guest  :" << stud.guest.numOfGuest << "x RM" << right << GUEST_BASE_PRICE << endl;

	cout << "\nMeal Preferences:" << endl;
	cout << left << setw(10) << "Student: " << setw(31) << identifyStudentMeal(stud) << setw(2) << "RM" << getMealPrice(stud.meals.studentMeal) << endl;

	for (int i = 0; i < stud.guest.numOfGuest; i++) {
		string guestLabel = "Guest " + to_string(i + 1) + ": ";
		cout << left << setw(10) << guestLabel << setw(31) << identifyGuestMeal(stud, i) << setw(2) << "RM" << getMealPrice(stud.meals.guestMeals[i]) << endl;
	}

	cout << string(45, '-') << endl;
	cout << left << setw(37) << "Total Amount:" << "RM" << right << fixed << setprecision(2) << calculateTotal(stud) << endl;
	cout << string(45, '-') << endl;

	enterContinue();
}

bool getConfirmation() {
	int choice;

	cout << "\n---------------------------------------------------------------------";
	cout << "\n[1] Confirm    [2] Change Payment Method    [3] Cancel Registration" << endl;
	choice = getValidInt("Enter your choice: ", 1, 3);

	if (choice == 1) {
		return true;
	}
	else if (choice == 2) {
		return false; // Return false for edit
	}
	else { // choice == 3
		if (askYesNo("Are you confirm you want to cancel registration(Y/N): ")) {
			cout << "You have cancelled your registration" << endl;
			enterContinue();
			throw runtime_error("Registration cancelled during payment"); // Throw exception to break out completely
		}
		else {
			cout << "Registration not cancelled. Continuing..." << endl;
			enterContinue();
			return getConfirmation(); // Show the confirmation menu again
		}
	}
}

bool processOnlineBanking(Payment& payment) {
	regex accountPattern("^\\d{10,12}$");
	string banks[] = { "Maybank2u", "CIMB Clicks", "Public Bank", "RHB Now", "Hong Leong Connect", "Return to Previous Page" };
	int bankChoice;

	system("cls");
	cout << "\n--- Online Banking (FPX) ---" << endl;
	cout << "Please select your bank:" << endl;
	for (int i = 0; i < sizeof(banks) / sizeof(banks[0]); ++i) {
		cout << i + 1 << ". " << banks[i] << endl;
	}
	bankChoice = getValidInt("Enter your choice (1-6): ", 1, 6);

	if (bankChoice == 6) {
		return false;
	}

	payment.bankName = banks[bankChoice - 1];
	do {
		cout << "\nEnter Bank Account Number (10-12 digits): ";
		getline(cin, payment.bankAccountNumber);
		if (!regex_match(payment.bankAccountNumber, accountPattern)) {
			cout << "Error: Invalid account number format." << endl;
		}
	} while (!regex_match(payment.bankAccountNumber, accountPattern));

	int accountTypeChoice;
	cout << "\nSelect Account Type:\n1. Savings\n2. Current" << endl;
	accountTypeChoice = getValidInt("Enter choice (1-2): ", 1, 2);

	payment.bankAccountType = (accountTypeChoice == 1) ? "Savings" : "Current";

	cout << "\n--- Please Confirm Your Details ---" << endl;
	cout << "Bank:           " << payment.bankName << endl;
	cout << "Account Number: " << payment.bankAccountNumber << endl;
	cout << "Account Type:   " << payment.bankAccountType << endl;

	try {
		if (getConfirmation()) {
			cout << "Redirecting to " << payment.bankName << endl;
			return true;
		}
		else {
			system("cls");
			return false;
		}
	}
	catch (const runtime_error& e) {
		throw; // re-throw the exception to be caught by processPayment
	}
}

bool processCardPayment(Payment& payment) {
	regex namePattern("^[a-zA-Z\\s]+$");
	regex cardPattern("^\\d{16}$");
	regex expiryPattern("^(0[1-9]|1[0-2])\\/([2-9][0-9])$");
	regex cvvPattern("^\\d{3,4}$");

	system("cls");
	cout << "\n--- Debit/Credit Card Details ---" << endl;
	do {
		cout << "Enter Cardholder Name: ";
		getline(cin, payment.cardHolderName);
		if (!regex_match(payment.cardHolderName, namePattern) || payment.cardHolderName.empty()) {
			cout << "Error: Invalid name. Please use letters and spaces only." << endl;
		}
	} while (!regex_match(payment.cardHolderName, namePattern) || payment.cardHolderName.empty());
	do {
		cout << "Enter 16-digit Card Number: ";
		getline(cin, payment.cardNumber);
		if (!regex_match(payment.cardNumber, cardPattern)) {
			cout << "Error: Invalid card number. Please enter exactly 16 digits." << endl;
		}
	} while (!regex_match(payment.cardNumber, cardPattern));
	do {
		cout << "Enter Expiry Date (MM/YY): ";
		getline(cin, payment.cardExpiryDate);
		if (!regex_match(payment.cardExpiryDate, expiryPattern)) {
			cout << "Error: Invalid format or expired date. Please use MM/YY." << endl;
		}
	} while (!regex_match(payment.cardExpiryDate, expiryPattern));
	do {
		cout << "Enter CVV/CVC (3 or 4 digits): ";
		getline(cin, payment.cardCvv);
		if (!regex_match(payment.cardCvv, cvvPattern)) {
			cout << "Error: Invalid CVV. Please enter 3 or 4 digits." << endl;
		}
	} while (!regex_match(payment.cardCvv, cvvPattern));

	cout << "\n--- Please Confirm Your Details ---" << endl;
	cout << "Cardholder Name: " << payment.cardHolderName << endl;
	cout << "Card Number:     " << "************" + payment.cardNumber.substr(12) << endl;
	cout << "Expiry Date:     " << payment.cardExpiryDate << endl;

	try {
		if (getConfirmation()) {
			cout << "Processing card payment..." << endl;
			return true;
		}
		else {
			system("cls");
			return false;
		}
	}
	catch (const runtime_error& e) {
		throw; // re-throw the exception to be caught by processPayment
	}
}

bool processEWalletPayment(Payment& payment) {
	regex phonePattern("01[0-9]-\\d{7,8}");

	system("cls");
	cout << "\n--- Touch 'n Go eWallet Payment ---" << endl;
	do {
		cout << "Enter your registered Phone Number (e.g., 012-2345678): ";
		getline(cin, payment.eWalletPhoneNum);
		if (!regex_match(payment.eWalletPhoneNum, phonePattern)) {
			cout << "Error: Invalid phone number format. Please start with '01' followed by 8 or 9 digits." << endl;
		}
	} while (!regex_match(payment.eWalletPhoneNum, phonePattern));

	cout << "\n--- Please Confirm Your Details ---" << endl;
	cout << "eWallet Phone Number: " << payment.eWalletPhoneNum << endl;

	try {
		if (getConfirmation()) {
			cout << "A payment request has been sent to your eWallet app." << endl;
			return true;
		}
		else {
			system("cls");
			return false;
		}
	}
	catch (const runtime_error& e) {
		throw; // re-throw the exception to be caught by processPayment
	}
}


void generateReceipt(Payment payment, Student stud) {
	cout << "\n" << string(45, '-') << endl;
	cout << setw(32) << "PAYMENT RECEIPT" << endl;
	cout << "\n" << string(45, '-') << endl;
	cout << left << setw(20) << "Registration ID:" << stud.regNum << endl;
	cout << left << setw(20) << "Transaction ID:" << (payment.transactionId.empty() ? "N/A" : payment.transactionId) << endl;
	cout << left << setw(20) << "Payment Date:" << (payment.paymentDate.empty() ? "N/A" : payment.paymentDate) << endl;
	cout << string(45, '-') << endl;

	// Payment method details
	cout << left << setw(20) << "Payment Method:" << payment.paymentMethod << endl;
	if (payment.paymentMethod == "Debit/Credit Card") {
		cout << left << setw(20) << "Cardholder Name:" << payment.cardHolderName << endl;
		string maskedCard = "**** **** **** " + payment.cardNumber.substr(12);
		cout << left << setw(20) << "Card Number:" << maskedCard << endl;
	}
	else if (payment.paymentMethod == "Online Banking (FPX)") {
		cout << left << setw(20) << "Bank:" << payment.bankName << endl;
		string maskedAccount = string(payment.bankAccountNumber.length() - 4, '*') + payment.bankAccountNumber.substr(payment.bankAccountNumber.length() - 4);
		cout << left << setw(20) << "Account Number:" << maskedAccount << endl;
	}
	else if (payment.paymentMethod == "Touch 'n Go eWallet") {
		cout << left << setw(20) << "eWallet Number:" << payment.eWalletPhoneNum << endl;
	}

	cout << string(45, '-') << endl;
	cout << "\nHead of Charge:" << endl;
	cout << left << setw(41) << "Student:" << "RM" << right << STUDENT_BASE_PRICE << endl;
	cout << left << setw(38) << "Guest  :" << stud.guest.numOfGuest << "x RM" << right << GUEST_BASE_PRICE << endl;

	cout << "\nMeal Preferences:" << endl;
	cout << left << setw(10) << "Student: " << setw(31) << identifyStudentMeal(stud) << setw(2) << "RM" << getMealPrice(stud.meals.studentMeal) << endl;

	for (int i = 0; i < stud.guest.numOfGuest; i++) {
		string guestLabel = "Guest " + to_string(i + 1) + ": ";
		cout << left << setw(10) << guestLabel << setw(31) << identifyGuestMeal(stud, i) << setw(2) << "RM" << getMealPrice(stud.meals.guestMeals[i]) << endl;
	}

	cout << string(45, '-') << endl;
	cout << left << setw(37) << "Total Amount:" << "RM" << right << fixed << setprecision(2) << calculateTotal(stud) << endl;
	cout << string(45, '-') << endl;


	//write in file (unchanged)
	ofstream recordFile("paymentRecord.txt", ios::app);
	if (recordFile.is_open()) {
		recordFile << stud.regNum << ","
			<< payment.transactionId << ","
			<< payment.paymentDate << ","
			<< payment.paymentMethod << ","
			<< fixed << setprecision(2) << calculateTotal(stud) << "," // Ensure consistent precision in file
			<< stud.name << ","
			<< stud.className << endl;
		recordFile.close();
	}

	enterContinue();
}

void initializeTransactionCount() {
	ifstream checkFile(TRANSACTION_COUNT_FILE);
	if (!checkFile.is_open()) {
		ofstream createFile(TRANSACTION_COUNT_FILE);
		if (createFile.is_open()) {
			createFile << 0 << endl;
			createFile.close();
		}
	}
}

int getTransactionCount() {
	ifstream file(TRANSACTION_COUNT_FILE);
	int count = 0;
	if (file.is_open()) {
		file >> count;
		file.close();
	}
	return count;
}

void storeTransactionCount(int count) {
	ofstream file(TRANSACTION_COUNT_FILE);
	if (file.is_open()) {
		file << count << endl;
		file.close();
	}
	else {
		cout << "Error: Unable to update transaction count." << endl;
	}
}

string generateTransactionId(int& transactionNumberOut) {
	int lastTransactionNum = getTransactionCount();

	transactionNumberOut = lastTransactionNum + 1;

	stringstream newIdSs;
	newIdSs << "T" << transactionNumberOut;

	return newIdSs.str();
}

string getCurrentDateTime() {
	time_t now = time(0);
	char buffer[30];
	ctime_s(buffer, sizeof(buffer), &now);
	string dateTime = buffer;
	dateTime.pop_back();
	return dateTime;
}

// ============================== REPORT MODULE =======================================

void reportLogo() {
	cout << "    /|~|\\" << endl;
	cout << "   / |=| \\" << endl;
	cout << "  /  | |  \\	__________                             __   " << endl;
	cout << " |   | |   |	\\______   \\ ____ ______   ____________/  |_ " << endl;
	cout << " |   | |   |	|       _// __ \\\\____ \\ /  _ \\_  __ \\   __\\" << endl;
	cout << " |   | |   |	|    |   \\  ___/|  |_> >  <_> )  | \\/|  |  " << endl;
	cout << " |   |=|   |	|____|_  /\\___  >   __/ \\____/|__|   |__|  " << endl;
	cout << " |  //A\\\\  |	       \\/      \\/|__|                       " << endl;
	cout << " | /// \\\\\\ |" << endl;
	cout << " |///   \\\\\\|" << endl;
	cout << " `         `" << endl;
}

void reportMenu() {
	int choice;

	do {
		system("cls");

		reportLogo();
		cout << "-------------------- R E P O R T  M E N U --------------------" << endl;
		cout << "1. Registration Report" << endl;
		cout << "2. Feedback Report" << endl;
		cout << "3. Awards Report" << endl;
		cout << "4. Payments Report" << endl;
		cout << "5. Return to Main Menu" << endl;
		cout << "--------------------------------------------------------------" << endl;

		choice = getValidInt("Enter your choice: ", 1, 5);

		switch (choice) {
		case 1:
			registrationReport();
			break;
		case 2:
			feedbackReport();
			break;
		case 3:
			awardReport();
			break;
		case 4:
			paymentReport();
			break;
		case 5:
			cout << "Returning to main menu...\n";
			cin.get();
			break;
		}
	} while (choice != 5);
}

void registrationReport() {
	vector<Student> students = loadFromFile();
	int alphaCount = 0, betaCount = 0, gammaCount = 0;
	int alphaGuests = 0, betaGuests = 0, gammaGuests = 0;
	int totalGuests = 0;
	system("cls");
	reportLogo();

	cout << "-------------------- R E G I S T R A T I O N  R E P O R T --------------------\n" << endl;

	//if empty
	if (students.empty()) {
		cout << "\nNo registration records found!" << endl;
		cout << "\nPress Enter to return...";
		cin.get();
		return;
	}

	//else
	cout << left << setw(8) << "REG NO"
		<< setw(20) << "NAME"
		<< setw(12) << "CLASS"
		<< setw(15) << "PHONE"
		<< setw(8) << "GUESTS" << endl;
	cout << "------------------------------------------------------------------------------" << endl;

	for (const Student& student : students) {
		cout << left << setw(8) << toUpper(student.regNum)
			<< setw(20) << toUpper(student.name)
			<< setw(12) << toUpper(student.className)
			<< setw(15) << toUpper(student.phoneNum)
			<< setw(8) << student.guest.numOfGuest << endl;

		if (student.className == "Alpha") {
			alphaCount++;
			alphaGuests += student.guest.numOfGuest;
		}
		else if (student.className == "Beta") {
			betaCount++;
			betaGuests += student.guest.numOfGuest;
		}
		else if (student.className == "Gamma") {
			gammaCount++;
			gammaGuests += student.guest.numOfGuest;
		}

		totalGuests += student.guest.numOfGuest;
	}

	cout << "------------------------------------------------------------------------------" << endl;

	// Display summary table
	cout << "\n\n-------------------- S U M M A R Y ----------------------\n " << endl;
	cout << setw(10) << "CLASS"
		<< setw(10) << "STUDENTS"
		<< setw(10) << "GUESTS"
		<< setw(12) << "TOTAL PEOPLE" << endl;
	cout << "---------------------------------------------------------" << endl;

	cout << setw(10) << "ALPHA"
		<< setw(10) << alphaCount
		<< setw(10) << alphaGuests
		<< setw(12) << alphaCount + alphaGuests << endl;

	cout << setw(10) << "BETA"
		<< setw(10) << betaCount
		<< setw(10) << betaGuests
		<< setw(12) << betaCount + betaGuests << endl;

	cout << setw(10) << "GAMMA"
		<< setw(10) << gammaCount
		<< setw(10) << gammaGuests
		<< setw(12) << gammaCount + gammaGuests << endl;

	cout << "---------------------------------------------------------" << endl;
	cout << setw(10) << "TOTAL"
		<< setw(10) << students.size()
		<< setw(10) << totalGuests
		<< setw(12) << students.size() + totalGuests << endl;

	cout << "\nPress Enter to return...";
	cin.get();
}

void feedbackReport() {
	vector<Feedback> feedbackList = loadFeedback("feedback.txt");
	int studentCount = 0, guestCount = 0;
	int studentStarTotal = 0, guestStarTotal = 0;


	system("cls");
	reportLogo();

	cout << "-------------------- F E E D B A C K  R E P O R T --------------------\n" << endl;

	//if empty
	if (feedbackList.empty()) {
		cout << "No feedback found." << endl;
		cout << "\n----------------------------------------------------------------------" << endl;
		cout << "\nPress Enter to return...";
		cin.get();
		return;
	}

	//else
	cout << left << setw(5) << "NO"
		<< setw(10) << "ROLE"
		<< setw(6) << "STAR"
		<< "COMMENT" << endl;
	cout << "----------------------------------------------------------------------" << endl;

	int starTotal = 0;
	for (int i = 0; i < feedbackList.size(); i++) {
		cout << left << setw(5) << i + 1
			<< setw(10) << toUpper(feedbackList[i].role)
			<< setw(6) << feedbackList[i].star
			<< toUpper(feedbackList[i].comment) << endl;
		starTotal += feedbackList[i].star;
	}

	for (const Feedback& fb : feedbackList) {
		if (fb.role == "student") {
			studentCount++;
			studentStarTotal += fb.star;
		}
		else {
			guestCount++;
			guestStarTotal += fb.star;
		}
	}

	//check any student/guest feedback or not to prevent divide by 0, if it not exist, return false and use the initial value which is 0
	double studentAvg = studentCount > 0 ? double(studentStarTotal) / studentCount : 0;
	double guestAvg = guestCount > 0 ? double(guestStarTotal) / guestCount : 0;
	double overallAvg = double(starTotal) / feedbackList.size();

	// display summary table
	cout << "\n\n-------------------- S U M M A R Y ----------------------\n " << endl;
	cout << left << setw(15) << "ROLE"
		<< setw(12) << "FEEDBACKS"
		<< setw(15) << "AVERAGE RATING" << endl;
	cout << "---------------------------------------------------------" << endl;

	cout << setw(15) << "STUDENTS"
		<< setw(12) << studentCount
		<< setw(15) << fixed << setprecision(1) << studentAvg << endl;

	cout << setw(15) << "GUESTS"
		<< setw(12) << guestCount
		<< setw(15) << fixed << setprecision(1) << guestAvg << endl;

	cout << "---------------------------------------------------------" << endl;
	cout << setw(15) << "OVERALL"
		<< setw(12) << feedbackList.size()
		<< setw(15) << fixed << setprecision(1) << overallAvg << endl;

	cout << "\nPress Enter to return...";
	cin.get();
}

void awardReport() {
	vector<Award> awards = readAwards();
	string categories[] = {
		"SPM Academic Awards",
		"Subject Specific Awards",
		"Cocurricular Awards",
		"Leadership Awards",
		"Special and National Awards"
	};
	int counts[5] = { 0 };
	int total = 0;

	system("cls");
	reportLogo();

	cout << "------------------------- A W A R D S  R E P O R T -------------------------\n" << endl;

	if (awards.empty()) {
		cout << "\nNo awards found.\n";
		cout << "\nPress Enter to return...";
		cin.get();
		return;
	}

	cout << left << setw(5) << "NO"
		<< setw(30) << "CATEGORY"
		<< setw(30) << "AWARD NAME"
		<< setw(30) << "RECIPIENT" << endl;
	cout << "---------------------------------------------------------------------------" << endl;

	for (int i = 0; i < awards.size(); i++) {
		cout << left << setw(5) << i + 1
			<< setw(30) << toUpper(awards[i].category)
			<< setw(30) << toUpper(awards[i].awardName)
			<< setw(30) << toUpper(awards[i].recipientName) << endl;
	}

	cout << "---------------------------------------------------------------------------" << endl;

	cout << "\n\n------------------- S U M M A R Y ---------------------\n " << endl;

	for (const Award& award : awards) {
		for (int i = 0; i < 5; i++) {
			if (toUpper(award.category) == toUpper(categories[i])) {
				counts[i]++;
				break;
			}
		}
	}

	cout << left << setw(30) << "CATEGORIES"
		<< setw(15) << "ASSIGNED RECIPIENT" << endl;
	cout << string(55, '-') << endl;

	for (int i = 0; i < 5; i++) {
		cout << setw(30) << toUpper(categories[i])
			<< setw(15) << counts[i] << endl;
		total += counts[i];
	}

	cout << string(55, '-') << endl;
	cout << setw(30) << "TOTAL"
		<< setw(15) << total << endl;

	cout << "\nPress Enter to return...";
	cin.get();
}

void paymentReport() {
	vector<PaymentRecord> record = loadPaymentRecords();

	system("cls");
	reportLogo();

	cout << "---------------------------------------------- P A Y M E N T  R E P O R T ----------------------------------------------" << endl;

	if (record.empty()) {
		cout << "\nNo record found.\n";
		cout << "\nPress Enter to return...";
		cin.get();
		return;
	}

	cout << endl;
	cout << left << setw(12) << "Reg ID"
		<< setw(16) << "Transaction ID"
		<< setw(28) << "Date/Time"
		<< setw(23) << "Method"
		<< setw(14) << "Amount(RM)"
		<< setw(20) << "Student"
		<< setw(10) << "Class" << endl;
	cout << string(120, '-') << endl;

	double totalAmount = 0.0;
	for (const auto& payment : record) {
		cout << left << setw(12) << payment.registrationId
			<< setw(16) << payment.transactionId
			<< setw(28) << payment.paymentDate
			<< setw(23) << toUpper(payment.paymentMethod)
			<< setw(14) << payment.amount
			<< setw(20) << toUpper(payment.studentName)
			<< setw(10) << toUpper(payment.className) << endl;
		totalAmount += stod(payment.amount);
	}

	cout << string(120, '-') << endl;

	cout << "\nTOTAL AMOUNT: " << "RM " << totalAmount << endl;

	enterContinue();
}

vector<PaymentRecord> loadPaymentRecords() {
	vector<PaymentRecord> records;
	ifstream file("paymentRecord.txt");
	string line;

	//read line by line
	while (getline(file, line)) {
		if (!line.empty()) {
			stringstream ss(line);

			PaymentRecord r;

			getline(ss, r.registrationId, ',');
			getline(ss, r.transactionId, ',');
			getline(ss, r.paymentDate, ',');
			getline(ss, r.paymentMethod, ',');
			getline(ss, r.amount, ',');
			getline(ss, r.studentName, ',');
			getline(ss, r.className, ',');

			// add into vector
			records.push_back(r);
		}
	}
	return records;
}

// ============================== AWARD MODULE =====================================
void awardLogo() {
	cout << "  _______      " << endl;
	cout << " |       |     " << endl;
	cout << "(|       |)       _                        _ " << endl;
	cout << " |       |       /_\\__      ____ _ _ __ __| |" << endl;
	cout << "  \\     /       //_\\\\ /\\ / / _` | '__/ _` |" << endl;
	cout << "   `---'       /  _  \\ V  V / (_| | | | (_| |" << endl;
	cout << "   _|_|_       \\_/ \\_/\\_/\\_/ \\__,_|_|  \\__,_|" << endl;
	cout << "" << endl;
}

void awardMenu() {
	int option;
	do {
		system("cls");
		awardLogo();

		cout << "----- A W A R D  S U B - M E N U ----- " << endl;
		cout << "1. Assign Award " << endl;
		cout << "2. Edit Award Record " << endl;
		cout << "3. Delete Award Record " << endl;
		cout << "4. View Award Record" << endl;
		cout << "0. Back to Main Menu" << endl;

		option = getValidInt("Please select your option: ", 0, 4);

		switch (option) {
		case 1:
			assignAward();
			break;

		case 2:
			editAward();
			break;

		case 3:
			deleteAward();
			break;

		case 4:
			viewAward();
			break;

		case 0:
			cout << "Returning to main menu...";
			cin.get();
			break;

		default:
			cout << "Invalid choice. Please try again";
			cin.get();
			break;
		}

	} while (option != 0);
}

void assignAward() {

	Award award;
	string input;
	int categoryChoice;
	char choice;
	bool checkValid;

	do {
		system("cls");
		awardLogo();

		cout << "--------------- A S S I G N  A W A R D ----------------\n" << endl;
		cout << "Please enter the information for assigning the award " << endl;
		cout << "You can enter 0 to go back to sub-menu\n" << endl;
		cout << "-------------------------------------------------------" << endl;

		displayCategory();

		vector<string> categories = getValidCategories();
		do {
			categoryChoice = getValidInt("\nEnter category number (1-5): ", 0, categories.size());

			if (categoryChoice == 0)
				return; // go back
		} while (categoryChoice < 1 || categoryChoice > categories.size());

		award.category = categories[categoryChoice - 1];

		cout << "Award Name (max 25 characters): ";
		do {
			getline(cin, input);

			if (input == "0")
				return;
			if (input.empty()) {
				cout << "Award name cannot be empty. Please try again: ";
			}
			else if (input.length() > 25) {
				cout << "Award name too long! Please enter within 25 characters: ";
			}
		} while (input.empty() || input.length() > 25);

		award.awardName = input;

		cout << "--------------------------------------------------------" << endl;
		cout << "| You can assign a same award to multiple recipients.  |" << endl;
		cout << "| Enter 0 when you want to stop assign.                |" << endl;
		cout << "--------------------------------------------------------\n" << endl;

		// add multiple recipients with do-while
		ofstream assign("award.txt", ios::app); //append
		do {
			cout << "Recipient Name (max 25 characters): ";
			getline(cin, input);

			if (input == "0")
				break;

			if (input.empty()) {
				cout << "Recipient name cannot be empty.\n";
			}
			else if (input.length() > 25) {
				cout << "Recipient name too long! Please enter within 25 characters.\n";
			}
			else {
				award.recipientName = input;
				assign << award.category << "," << award.awardName << "," << award.recipientName << endl;
				cout << "Award assigned to " << award.recipientName << " successfully!\n";
			}
		} while (true);

		enterContinue();

		// assign next student
		do {
			checkValid = true;
			system("cls");
			cout << "Do you want to assign another awards? " << endl;
			cout << "-----------------------------" << endl;
			cout << "| Y / y as YES, N / n as NO | " << endl;
			cout << "-----------------------------" << endl;
			cout << "Please enter your choice: ";
			cin >> choice;
			cin.ignore();


			if (choice == 'N' || choice == 'n') {
				checkValid = false;
				cout << "\nReturning sub-menu..." << endl;
				enterContinue();
				return;
			}
			else if (choice == 'Y' || choice == 'y') {
				checkValid = false;
				cout << "\nAssign other awards..." << endl;
				enterContinue();
			}
			else {
				cout << "\nInvalid input. Please try again." << endl;
				enterContinue();
			}
		} while (checkValid == true);

	} while (choice == 'Y' || choice == 'y');
}

void editAward() {
	vector<Award> awards = readAwards();

	if (awards.empty()) {
		system("cls");
		cout << "-------------------------------------------- R E C O R D -------------------------------------------\n" << endl;
		cout << setw(60) << "No record found. " << endl;
		cout << "----------------------------------------------------------------------------------------------------" << endl;
		cout << "|                                   E D I T  A W A R D  R E C O R D                                |" << endl;
		cout << "----------------------------------------------------------------------------------------------------" << endl;
		enterContinue();
		return;
	}

	char continueEdit = 'Y';

	do {
		system("cls");
		awardLogo();
		cout << "-------------------------------------------- R E C O R D -------------------------------------------\n";
		for (int i = 0; i < awards.size(); i++) {
			cout
				<< "| " << i + 1 << ". "
				<< left << setw(30) << toUpper(awards[i].category) << "| "
				<< left << setw(30) << toUpper(awards[i].awardName) << "| "
				<< left << setw(30) << toUpper(awards[i].recipientName) << "| " << endl;
		}
		cout << "----------------------------------------------------------------------------------------------------" << endl;
		cout << "|                                   E D I T  A W A R D  R E C O R D                                |" << endl;
		cout << "----------------------------------------------------------------------------------------------------" << endl;

		int choice = getValidInt("\nEnter award number to edit (Enter 0 to return sub-menu): ", 0, awards.size());

		if (choice == 0) {
			cout << "Returning to sub-menu... " << endl;
			enterContinue();
			return;
		}

		Award& a = awards[choice - 1]; // reference to chosen award
		bool editCompleted = false;

		while (!editCompleted) {
			system("cls");

			awardLogo();
			cout << "-----------------------------" << endl;
			cout << "| What do you want to edit? |" << endl;
			cout << "| 1. Category               |" << endl;
			cout << "| 2. Award Name             |" << endl;
			cout << "| 3. Recipient Name         |" << endl;
			cout << "| 4. Finish Editing         |" << endl;
			cout << "-----------------------------" << endl;

			cout << "\nNow Editing: \n"
				<< "Category      : " << toUpper(a.category)
				<< "\nAward Name    : " << toUpper(a.awardName)
				<< "\nRecipient Name: " << toUpper(a.recipientName) << endl;

			int editChoice = getValidInt("\nEnter your choice: ", 1, 4);

			string input;
			vector<string> categories = getValidCategories();

			switch (editChoice) {
			case 1: {
				displayCategory();
				int catChoice = getValidInt("\nEnter new category number (0 to cancel): ", 0, categories.size());

				if (catChoice == 0) {
					cout << "Edit cancelled..." << endl;
					enterContinue();
					break;
				}

				if (askYesNo("Are you confirm want to change category? (Y/N): ")) {
					a.category = categories[catChoice - 1];
					saveAwards(awards);
					cout << "\nAward category updated successfully!";
					enterContinue();
				}
				else {
					cout << "Edit cancelled." << endl;
					enterContinue();
				}
				break;
			}

			case 2: {
				do {
					cout << "\nNew Award Name (max 25 characters, 0 to cancel): ";
					getline(cin, input);

					if (input == "0") {
						cout << "Edit cancelled..." << endl;
						enterContinue();
						break;
					}

					if (input.empty()) {
						cout << "Award name cannot be empty.\n";
					}
					else if (input.length() > 25) {
						cout << "Award name too long! Please enter within 25 characters.\n";
					}
					else {
						if (askYesNo("Are you confirm to change award name? (Y/N): ")) {
							a.awardName = input;
							saveAwards(awards);
							cout << "\nAward name updated successfully!";
							enterContinue();
							break;
						}
						else {
							cout << "Edit cancelled." << endl;
							enterContinue();
							break;
						}
					}
				} while (true);
				break;
			}

			case 3: {
				do {
					cout << "\nNew Recipient Name (max 25 characters, 0 to cancel): ";
					getline(cin, input);

					if (input == "0") {
						cout << "Edit cancelled..." << endl;
						enterContinue();
						break;
					}

					if (input.empty()) {
						cout << "Recipient name cannot be empty.\n";
					}
					else if (input.length() > 25) {
						cout << "Recipient name too long! Please enter within 25 characters.\n";
					}
					else {
						if (askYesNo("Are you confirm to change recipient name? (Y/N): ")) {
							a.recipientName = input;
							saveAwards(awards);
							cout << "\nRecipient name updated successfully!";
							enterContinue();
							break;
						}
						else {
							cout << "Edit cancelled." << endl;
							enterContinue();
							break;
						}
					}
				} while (true);
				break;
			}

			case 4:
				editCompleted = true;
				cout << "\nEditing completed." << endl;
				break;

			default:
				cout << "Invalid choice. Please try again";
				cin.get();
			}
		}

		cout << endl;
		// Ask if user wants to edit another award
		if (askYesNo("Do you want to edit another award? (Y/N): ")) {
			enterContinue();
			// set Y to loop back
			continueEdit = 'Y';
		}
		else {
			cout << "Returning to sub-menu..." << endl;
			enterContinue();
			return;
		}

	} while (continueEdit == 'Y');
}

void deleteAward() {
	vector<Award> awards = readAwards();

	if (awards.empty()) {
		system("cls");
		cout << "-------------------------------------------- R E C O R D -------------------------------------------\n" << endl;
		cout << setw(60) << "No record found. " << endl;
		cout << "----------------------------------------------------------------------------------------------------" << endl;
		cout << "|                                 D E L E T E  A W A R D  R E C O R D                              |" << endl;
		cout << "----------------------------------------------------------------------------------------------------" << endl;
		enterContinue();
		return;
	}

	char continueChoice;

	do {
		system("cls");
		awardLogo();
		cout << "-------------------------------------------- R E C O R D -------------------------------------------\n";
		for (int i = 0; i < awards.size(); i++) {
			cout
				<< "| " << i + 1 << ". "
				<< left << setw(30) << toUpper(awards[i].category) << "| "
				<< left << setw(30) << toUpper(awards[i].awardName) << "| "
				<< left << setw(30) << toUpper(awards[i].recipientName) << "| " << endl;
		}
		cout << "----------------------------------------------------------------------------------------------------" << endl;
		cout << "|                                 D E L E T E  A W A R D  R E C O R D                              |" << endl;
		cout << "----------------------------------------------------------------------------------------------------" << endl;

		int choice = getValidInt("\nEnter award number to delete (Enter 0 to return to sub-menu): ", 0, awards.size());

		if (choice == 0) {
			cout << "Returning to sub-menu... " << endl;
			enterContinue();
			return;
		}

		// Confirm deletion
		Award& a = awards[choice - 1];
		cout << "\nRecord to delete:" << endl;
		cout << "Category      : " << toUpper(a.category) << endl;
		cout << "Award Name    : " << toUpper(a.awardName) << endl;
		cout << "Recipient Name: " << toUpper(a.recipientName) << endl;

		cout << endl;

		if (askYesNo("Are you confirm to delete this record? (Y/N)")) {
			awards.erase(awards.begin() + (choice - 1));
			saveAwards(awards);
			cout << "Award deleted successfully!" << endl;
			enterContinue();
		}
		else {
			cout << "Deletion cancelled." << endl;
			enterContinue();
		}

		// Check if there are any awards left
		if (awards.empty()) {
			cout << "No more awards to delete. Returning to sub-menu..." << endl;
			enterContinue();
			return;
		}

		// Ask if user wants to delete another award
		if (askYesNo("Do you want to delete another award? (Y/N): ")) {
			continueChoice = 'Y';
		}
		else {
			cout << "Returning to sub-menu..." << endl;
			enterContinue();
			return;
		}

	} while (continueChoice == 'Y');
}

void viewAward() {
	vector<Award> awards = readAwards();

	if (awards.empty()) {
		system("cls");
		cout << "-------------------------------------------- R E C O R D -------------------------------------------\n" << endl;
		cout << setw(60) << "No record found. " << endl;
		cout << "----------------------------------------------------------------------------------------------------" << endl;
		cout << "|                                   V I E W  A W A R D  R E C O R D                                |" << endl;
		cout << "----------------------------------------------------------------------------------------------------" << endl;
		enterContinue();
		return;
	}

	system("cls");
	awardLogo();
	cout << "-------------------------------------------- R E C O R D -------------------------------------------\n";
	for (int i = 0; i < awards.size(); i++) {
		cout
			<< "| " << i + 1 << ". "
			<< left << setw(30) << toUpper(awards[i].category) << "| "
			<< left << setw(30) << toUpper(awards[i].awardName) << "| "
			<< left << setw(30) << toUpper(awards[i].recipientName) << "| " << endl;
	}
	cout << "----------------------------------------------------------------------------------------------------" << endl;
	cout << "|                                   V I E W  A W A R D  R E C O R D                                |" << endl;
	cout << "----------------------------------------------------------------------------------------------------" << endl;
	cout << "\nPress enter to return sub-menu...";
	cin.get();
}

void displayCategory() {
	cout << "\nAWARD CATEGORY TABLE" << endl;
	cout << "----------------------------------" << endl;
	cout << "| 1. SPM Academic Awards         |" << endl;
	cout << "----------------------------------" << endl;
	cout << "| 2. Subject Specific Awards     |" << endl;
	cout << "----------------------------------" << endl;
	cout << "| 3. Cocurricular Awards         |" << endl;
	cout << "----------------------------------" << endl;
	cout << "| 4. Leadership Awards           |" << endl;
	cout << "----------------------------------" << endl;
	cout << "| 5. Special and National Awards |" << endl;
	cout << "----------------------------------" << endl;
}

//function to read award.txt
//use vector because want to return vector after reading the text file
vector<Award> readAwards() {
	vector<Award> award;
	ifstream inFile("award.txt");
	string line;

	while (getline(inFile, line)) {
		if (!line.empty()) {
			stringstream ss(line);

			// create a blank Award object to hold the value
			Award a;
			getline(ss, a.category, ',');
			getline(ss, a.awardName, ',');
			getline(ss, a.recipientName, ',');

			// add in to vector
			award.push_back(a);
		}
	}
	return award;
}

//to overwrite file after edit or delete
void saveAwards(const vector<Award>& awards) {
	ofstream outFile("award.txt", ios::trunc); //truncating to delete all the things in file first

	for (const Award& a : awards) {
		//rewrite it
		outFile << a.category << "," << a.awardName << "," << a.recipientName << endl;
	}
}

vector<string> getValidCategories() {
	return {
		"SPM Academic Awards",
		"Subject Specific Awards",
		"Cocurricular Awards",
		"Leadership Awards",
		"Special and National Awards"
	};
}


// ============================== FEEDBACK MODULE ==================================
void feedbackMenu() {
	Feedback fb;
	vector<Feedback> feedbackList;
	string fileName = "feedback.txt";
	int choice;

	do {
		system("cls");
		cout << "         .::----::.          " << endl;
		cout << "     .-+:. ...   ..==.       " << endl;
		cout << "   .-+.  ....        :+.      ______            _ _                _    " << endl;
		cout << "  .:=..:-:..:-:. :-:. .=.    |  ____|          | | |              | |   " << endl;
		cout << "  .=: .##*  +##. +##.  =.:   | |__ ___  ___  __| | |__   __ _  ___| | __" << endl;
		cout << "   .+.               .-**    |  __/ _ \\/ _ \\/ _` | '_ \\ / _` |/ __| |/ /" << endl;
		cout << "    .--            .:+       | | |  __/  __/ (_| | |_) | (_| | (__|   < " << endl;
		cout << "   .:+.:===--::-==++         |_|  \\___|\\___|\\__,_|_.__/ \\__,_|\\___|_|\\_\\" << endl;
		cout << "  .:*=:                      " << endl;

		cout << "\n----------Feedback Menu----------" << endl;
		cout << "| 1. Add Feedback               |" << endl;
		cout << "| 2. View Feedback              |" << endl;
		cout << "| 3. Update Feedback            |" << endl;
		cout << "| 4. Delete Feedback            |" << endl;
		cout << "| 5. Filter Feedback            |" << endl;
		cout << "| 0. Return                     |" << endl;
		cout << "---------------------------------" << endl;

		choice = getValidInt("Enter choice: ", 0, 5);

		if (choice == 1) {
			bool confirmed = inputFeedback(fb);

			if (confirmed) {
				feedbackList.push_back(fb);
				saveFeedback(feedbackList, fileName);
				feedbackList.clear();
				cout << "Feedback saved successfully! " << endl;
			}
		}
		else if (choice == 2) {
			readFeedback(fileName);
		}
		else if (choice == 3) {
			updateFeedback(fileName);
		}
		else if (choice == 4) {
			deleteFeedback(fileName);
		}
		else if (choice == 5) {
			filterFeedback(fileName);
		}
		else if (choice == 0) {
			return;
		}
		else {
			cout << "Invalid choice! " << endl;
		}
	} while (choice != 0);
}

string feedbackRoleSelection() {
	int roles = getValidInt("\n1. Student\n2. Guest\nPlease enter your role: ", 1, 2);

	if (roles == 1) {
		return "student";
	}
	else {
		return "guest";
	}
}

int feedbackStarRating() {
	return getValidInt("Enter star rating(1-5): ", 1, 5);
}

string feedbackComment() {
	string comment;
	cout << "Enter your comment: ";
	getline(cin, comment);

	return comment;
}

// ---------- CRUD functions ----------
bool inputFeedback(Feedback& fb) {
	fb.role = feedbackRoleSelection();
	fb.star = feedbackStarRating();
	fb.comment = feedbackComment();

	return inputFeedbackConfirmation(fb);
}

void inputFeedbackPreview(Feedback& fb) {

	system("cls");
	cout << "Your Feedback Preview " << endl;
	cout << "-------------------- " << endl;
	cout << "Role: " << fb.role << endl;
	cout << "Star: " << fb.star << endl;
	cout << "Comment: " << fb.comment << endl;
}

bool inputFeedbackConfirmation(Feedback& fb) {

	int choice;

	do {
		inputFeedbackPreview(fb);
		cout << "\n[1] Confirm    [2] Edit    [3] Cancel Feedback" << endl;
		choice = getValidInt("Enter your option: ", 1, 3);

		switch (choice) {
		case 1:
			cout << "Feedback Submitted. Thank you for your feedback." << endl;
			enterContinue();
			return true;
		case 2:
			editFeedback(fb);
			break;
		case 3:
			if (cancelFeedback(fb)) {
				return false; // feedback cancelled
			}
			break;
		}
	} while (choice == 2 || choice == 3);

	return false; // just for safety
}

void editFeedback(Feedback& fb) {

	int choice;
	inputFeedbackPreview(fb);

	cout << "\nWhich part do you want to modify? " << endl;
	cout << "1. Role" << endl;
	cout << "2. Star" << endl;
	cout << "3. Comment" << endl;
	choice = getValidInt("Enter your choice: ", 1, 3);

	if (choice == 1) {
		fb.role = feedbackRoleSelection();
	}
	else if (choice == 2) {
		fb.star = feedbackStarRating();
	}
	else {
		fb.comment = feedbackComment();
	}
}

bool cancelFeedback(Feedback& fb) {

	bool confirmation = askYesNo("Are you confirm you want to cancel your feedback(Y/N): ");

	if (confirmation) {
		cout << "Feedback cancelled. Returning to feedback menu" << endl;
		enterContinue();
		return true;
	}
	else {
		cout << "Feedback not cancelled. Continue editing..." << endl;
		enterContinue();
		return false;
	}
}

void saveFeedback(const vector<Feedback>& feedbackList, const string& fileName) {
	ofstream feedbackFile(fileName, ios::app); // append mode, new feedback will be added at the end of the file instead of overwriting everything
	if (!feedbackFile) {
		cout << "Error opening file!" << endl;
		return;
	}

	for (const Feedback& fb : feedbackList) {
		feedbackFile << fb.role << "|" << fb.star << "|" << fb.comment << endl;
	}

	feedbackFile.close();
}

void readFeedback(const string& fileName) {
	//ifstream feedbackFile(fileName);
	int starTotal = 0;
	double average = 0.0;
	vector<Feedback> feedbackList = loadFeedback(fileName); // return feedbackList
	if (feedbackList.empty()) {
		enterContinue();
		return;
	}

	string line;
	cout << endl;
	cout << setw(18) << setfill('-') << "" << " Feedback Records " << setw(19) << setfill('-') << "" << endl;
	cout << setfill(' ');
	cout << format("{:>3} {:>5} {:>12} {:>15}", "No", "Role", "Star", "Comment") << endl;
	cout << string(55, '-') << endl;

	for (int i = 0; i < feedbackList.size(); i++) {
		cout << left << setw(1) << " " << left << setw(4) << i + 1 << setw(15) << feedbackList[i].role
			<< setw(11) << feedbackList[i].star << setw(30) << feedbackList[i].comment << endl;
		starTotal += feedbackList[i].star;
	}
	average = (double)starTotal / feedbackList.size();
	cout << endl;
	cout << fixed << setprecision(2) << "The average rating star is: " << average;

	enterContinue();
}

// for updating and deleting
vector<Feedback> loadFeedback(const string& fileName) {
	vector<Feedback> feedbackList;
	ifstream feedbackFile(fileName);

	if (!feedbackFile) {
		cout << "No feedback record found." << endl;
		return feedbackList; // return empty if no file
	}

	string line;
	while (getline(feedbackFile, line)) {
		string role, star, comment;
		stringstream ss(line);

		getline(ss, role, '|');
		getline(ss, star, '|');
		getline(ss, comment);

		Feedback fb;
		fb.role = role;
		fb.star = stoi(star);
		fb.comment = comment;
		feedbackList.push_back(fb);
	}
	feedbackFile.close();
	return feedbackList;
}

// load and read together, readFeedback is for display the record, while the load is for update purpose
void updateFeedback(const string& fileName) {
	string confirmInput;
	vector<Feedback> feedbackList = loadFeedback(fileName);

	if (feedbackList.empty()) {
		enterContinue();
		return;
	}

	readFeedback(fileName); // display existing records
	int number = getValidInt("Enter the feedback number to update: ", 1, feedbackList.size());

	cout << endl;
	Feedback updatedFb = updateExistingFeedback(feedbackList[number - 1], number); // enter the new feedback 

	if (updatedFb.role != feedbackList[number - 1].role || updatedFb.star != feedbackList[number - 1].star ||
		updatedFb.comment != feedbackList[number - 1].comment) {
		feedbackList[number - 1] = updatedFb;
		overwriteFeedback(feedbackList, fileName);
	}
}

Feedback updateExistingFeedback(Feedback existingFb, int number) {
	Feedback fb = existingFb;
	int choice;

	do {
		system("cls");
		cout << "Feedback No." << number << endl;
		cout << "-------------" << endl;
		cout << "Role: " << fb.role << endl;
		cout << "Star: " << fb.star << endl;
		cout << "Comment: " << fb.comment << endl;

		cout << "\nWhat would you like to update? " << endl;
		cout << "1. Role" << endl;
		cout << "2. Star" << endl;
		cout << "3. Comment" << endl;
		cout << "4. Confirm update" << endl;
		cout << "5. Cancel update" << endl;

		choice = getValidInt("Enter your choice: ", 1, 5);

		switch (choice) {
		case 1:
			fb.role = feedbackRoleSelection();
			cout << "Role updated successfully! " << endl;
			enterContinue();
			break;
		case 2:
			fb.star = feedbackStarRating();
			cout << "Star updated successfully! " << endl;
			enterContinue();
			break;
		case 3:
			fb.comment = feedbackComment();
			cout << "Comment updated successfully! " << endl;
			enterContinue();
			break;
		case 4:
			cout << "Feedback updated confirmed. " << endl;
			enterContinue();
			return fb;
		case 5:
			cout << "Update cancelled. No changes made. " << endl;
			enterContinue();
			return existingFb;
		}
	} while (true);
}

// overwrite file with updated feedbackList and save it
void overwriteFeedback(vector<Feedback> feedbackList, string fileName) {
	ofstream feedbackFile(fileName, ios::trunc);
	if (!feedbackFile) {
		cout << "Error opening file! " << endl;
		return;
	}

	for (const Feedback& fb : feedbackList) {
		feedbackFile << fb.role << "|" << fb.star << "|" << fb.comment << endl;
	}
	feedbackFile.close();
}

void deleteFeedback(const string& fileName) {
	string confirmInput;
	vector<Feedback> feedbackList = loadFeedback(fileName);
	if (feedbackList.empty()) {
		enterContinue();
		return;
	}

	readFeedback(fileName);
	int number = getValidInt("\nEnter the feedback number that want to delete: ", 1, feedbackList.size());

	if (askYesNo("\nAre you sure you want to delete record No." + to_string(number) + "(Y/N):")) {
		feedbackList.erase(feedbackList.begin() + (number - 1));
		overwriteFeedback(feedbackList, fileName);
		cout << "\nFeedback deleted successfully!" << endl;
	}
	else {
		cout << "\nYou have cancelled your delete!" << endl;
	}

	enterContinue();
}

void filterFeedback(const string& fileName) {
	vector<Feedback> feedbackList = loadFeedback(fileName);
	int filterChoice;

	if (feedbackList.empty()) {
		enterContinue();
		return;
	}

	cout << "What would you like to filter? " << endl;
	cout << "1. role" << endl;
	cout << "2. star" << endl;
	filterChoice = getValidInt("Enter your choice: ", 1, 2);

	if (filterChoice == 1) {
		filterRole(feedbackList);
		enterContinue();
	}
	else {
		filterStar(feedbackList);
		enterContinue();
	}
}

void filterRole(vector<Feedback> feedbackList) {
	string role;

	cout << "Enter role to filter (guest/student): ";
	cin >> role;

	cout << endl;
	cout << "---------------- Feedback Records ----------------" << endl;
	cout << left << setw(5) << "No" << setw(10) << "Role" << setw(6) << "Star" << "Comment\n";
	cout << "--------------------------------------------------" << endl;

	int count = 0;
	for (int i = 0; i < feedbackList.size(); i++) {
		if (feedbackList[i].role == role) {
			cout << left << setw(5) << ++count << setw(10) << feedbackList[i].role
				<< setw(6) << feedbackList[i].star << feedbackList[i].comment << endl;
		}
	}
	if (count == 0) {
		cout << "\nNo feedback records found for role " << role << endl;
	}
	cin.ignore();
}

void filterStar(vector<Feedback> feedbackList) {
	int count = 0;
	int choice;

	choice = getValidInt("How many stars of feedback do you want to see(1-5): ", 1, 5);

	cout << endl;
	cout << "---------------- Feedback Records ----------------" << endl;
	cout << left << setw(5) << "No" << setw(10) << "Role" << setw(6) << "Star" << "Comment\n";
	cout << "--------------------------------------------------" << endl;

	for (int i = 0; i < feedbackList.size(); i++) {
		if (feedbackList[i].star == choice) {
			cout << left << setw(5) << ++count << setw(10) << feedbackList[i].role
				<< setw(6) << feedbackList[i].star << feedbackList[i].comment << endl;
		}
	}
	if (count == 0) {
		cout << "\nNo feedback records found with " << choice << " stars." << endl;
	}
}

int main() {

	initializeGuestSeatFile();
	repairSeatFile();
	initializeClassCount();
	initializeTransactionCount();
	startMenu();

	return 0;

}