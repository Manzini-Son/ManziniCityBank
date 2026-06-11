#include <iostream>
#include <fstream>
#include <ios>
#include <vector>
#include <string>
#include <limits>
using std::vector;
using std::ios;
using std::numeric_limits;
using std::streamsize;
using std::fstream;
using std::ifstream;
using std::ofstream;
using std::string;
using std::toupper;
using std::isalpha;
using std::isspace;
using std::tolower;
using std::cout;
using std::endl;
using std::cin;
using std::getline;
using std::cerr;

class Client;
class Spouse;
// Prototype of functions
void createClientDatabaseFile();
void saveClientDetails(const Client& client);
void saveSpouseDetails(const Spouse& spouse);
void viewClientDetails();
void addSpouseDetails();
void openSavingsAccount();
void openSaveLiteAccount();
void savingsAccount();
void saveLiteAccount();
void personalAccounts();
void businessAccounts();
void showAccounts();
void searchDatabase();
void updateClientDetails();
void allocateCard();
void deleteClientDetails();
// The first letter of a string is capitalised
string capitaliseFirstLetter(const string& input) {
    if (input.empty()) {
        return input;
    }
    string result = input;
    result[0] = toupper(result[0]);
    for (size_t i = 1; i < result.length(); ++i) {
        result[i] = tolower(result[i]);
    }
    return result;
}
// Colors for output
#define RED "\x1b[31m"
#define GREEN "\x1b[32m"
#define YELLOW "\x1b[33m"
#define BLUE "\x1b[34m"
#define RESET "\x1b[0m"
class Client {
public:
    string title;
    string firstName;
    string middleName;
    string lastName;
    string gender;
    int age;
    string dateOfBirth;
    string idNumber;
    string phoneNumber;
    string emailAddress;
    string maritalStatus;
    string occupation;
    string nationality;
    string houseNumber;
    string streetName;
    string town;
    string city;
    string postalCode;
    string province;
};
class Spouse {
public :
    string spouseTitle;
    string spouseFirstName;
    string spouseMiddleName;
    string spouseLastName;  
    string spouseGender;
    int spouseAge;
    string spouseDateOfBirth;
    string spouseIdNumber;
    string spousePhoneNumber;
    string spouseEmailAddress;
    string spouseMaritalStatus;
    string spouseOccupation;
    string spouseNationality;
    string spouseHouseNumber;
    string spouseStreetName;
    string spouseTown;
    string spouseCity;
    string spousePostalCode;
    string spouseProvince;  
};
// Helper functions
bool isValidTitle(const string& title) {
    if (title != "Mr" && title != "Ms" && title != "Miss" && title != "Mrs" && title != "Dr" && title != "Prof") {
        return false;
    }
    return true;
}
bool isValidString(const string& input) {
    for (unsigned char c : input) {
        if (!isalpha(c) && !isspace(c)) {
            return false;
        }
    }
    return true;
}
bool isValidGender(const string& gender) {
    if (gender != "Male" && gender != "Female" && gender != "Other") {
        return false;
    }
    return true;
}
bool isValidAge(int age) {
    if (age < 0 || age > 150) {
        return false;
    }
    return true;
}
bool isValidDateOfBirth(const string& dateOfBirth) {
    if (dateOfBirth.length() != 10 || dateOfBirth[2] != '/' || dateOfBirth[5] != '/' || dateOfBirth.find_first_not_of("0123456789/") != string::npos) {
        return false;
    }
    return true;
}
bool isValidIdNumber(const string& idNumber) {
    if (idNumber.length() != 13 || idNumber.find_first_not_of("0123456789") != string::npos) {
        return false;
    }
    return true;
}
bool isValidMaritalStatus(const string& maritalStatus) {
    if (maritalStatus != "Single" && maritalStatus != "Married" && maritalStatus != "Divorced" && maritalStatus != "Widowed" && maritalStatus != "Separated") {
        return false;
    }
    return true;
}
bool isValidPhoneNumber(const string& phoneNumber) {
    if (phoneNumber.length() != 10 || phoneNumber[0] != '0' || phoneNumber.find_first_not_of("0123456789") != string::npos) {
        return false;
    }
    return true;
}
bool isValidEmailAddress(const string& emailAddress) {
    if (emailAddress.find('@') == string::npos || emailAddress.find('.') == string::npos) {
        return false;
    }
    return true;
}
bool isValidProvince(const string& province) {
    if (province != "Eastern cape" && province != "Free state" && province != "Gauteng" && province != "Mpumalanga" && province != "Kwazulu-natal" && province != "Northern cape" && province != "North west" && province != "Western cape" && province != "Limpopo") {
        return false;
    }
    return true;
}
bool isValidPostalCode(const string& postalCode) {
    if (postalCode.length() != 4 || postalCode.find_first_not_of("0123456789") != string::npos) {
        return false;
    }
    return true;
}

// Function to create a client database file if it doesn't exist
void createClientDatabaseFile() {
    fstream file("users.txt", ios::in);
    if (!file) {
        cout << "Client database file not found. Creating new file.\n";
        ofstream outFile("users.txt");
        if (!outFile) {
            cerr << "Error creating file.\n";
            return;
        }
        outFile.close();
        cout << "Client database file created successfully.\n";
    } else {
        cout << "Client database file found.\n";
        file.close();
    }
}
// Function to save spouse details to the database
void saveSpouseDetails(const Spouse& spouse) {
    fstream userFile("users.txt", ios::app);
    if (!userFile.is_open()) {
        cerr << "Error opening user file.\n";
    }
    userFile << "Spouse Title: " << spouse.spouseTitle << "\n";
    userFile << "Spouse First Name: " << spouse.spouseFirstName << "\n";
    userFile << "Spouse Middle Name: " << spouse.spouseMiddleName << "\n";
    userFile << "Spouse Last Name: " << spouse.spouseLastName << "\n";
    userFile << "Spouse Gender: " << spouse.spouseGender << "\n";
    userFile << "Spouse Age: " << spouse.spouseAge << "\n";
    userFile << "Spouse Date of Birth: " << spouse.spouseDateOfBirth << "\n";
    userFile << "Spouse ID Number: " << spouse.spouseIdNumber << "\n";
    userFile << "Spouse Phone Number: " << spouse.spousePhoneNumber << "\n";
    userFile << "Spouse Email Address: " << spouse.spouseEmailAddress << "\n";
    userFile << "Spouse Marital Status: " << spouse.spouseMaritalStatus << "\n";
    userFile << "Spouse Occupation: " << spouse.spouseOccupation << "\n";
    userFile << "Spouse Nationality: " << spouse.spouseNationality << "\n";
    userFile << "Spouse House Number: " << spouse.spouseHouseNumber << "\n";
    userFile << "Spouse Street Name: " << spouse.spouseStreetName << "\n";
    userFile << "Spouse Town: " << spouse.spouseTown << "\n";
    userFile << "Spouse City: " << spouse.spouseCity << "\n";
    userFile << "Spouse Postal Code: " << spouse.spousePostalCode << "\n";
    userFile << "Spouse Province: " << spouse.spouseProvince << "\n";
    userFile.close();
}
// Function to save client details to the database
void saveClientDetails(const Client& client) {
    ofstream userFile("users.txt", ios::app);
    if (!userFile.is_open()) {
        cerr << "Error opening user file.\n";
        return;
    }
    userFile << "Title: " << client.title << "\n";
    userFile << "First Name: " << client.firstName << "\n";
    userFile << "Middle Name: " << client.middleName << "\n";
    userFile << "Last Name: " << client.lastName << "\n";
    userFile << "Gender: " << client.gender << "\n";
    userFile << "Age: " << client.age << "\n";
    userFile << "Date of Birth: " << client.dateOfBirth << "\n";
    userFile << "ID Number: " << client.idNumber << "\n";
    userFile << "Phone Number: " << client.phoneNumber << "\n";
    userFile << "Email Address: " << client.emailAddress << "\n";
    userFile << "Marital Status: " << client.maritalStatus << "\n";
    userFile << "Occupation: " << client.occupation << "\n";
    userFile << "Nationality: " << client.nationality << "\n";
    userFile << "House Number: " << client.houseNumber << "\n";
    userFile << "Street Name: " << client.streetName << "\n";
    userFile << "Town: " << client.town << "\n";
    userFile << "City: " << client.city << "\n";
    userFile << "Postal Code: " << client.postalCode << "\n";
    userFile << "Province: " << client.province << "\n";
    userFile << "----------------------------------------\n";
    userFile.close();
}
// Function to add spouse details to the database
void addSpouseDetails() {
    cout << "Enter spouse details\n";
    cout << "Title (Mr, Ms, Mrs, Miss, Dr, Prof): ";
    string spouseTitle;
    getline(cin, spouseTitle);
    spouseTitle = capitaliseFirstLetter(spouseTitle);
    while (!isValidTitle(spouseTitle)) {
        cerr << "Invalid input. Please enter a valid title (Mr, Ms, Mrs, Miss, Dr, Prof)\n";
        cout << "Title: ";
        getline(cin, spouseTitle);
        spouseTitle = capitaliseFirstLetter(spouseTitle);
    }
    // The user is prompted to input their first name, this cannot be left empty
    cout << "First name: ";
    string spouseFirstName;
    getline(cin, spouseFirstName);
    spouseFirstName = capitaliseFirstLetter(spouseFirstName);
    while (!isValidString(spouseFirstName)) {
        cerr << "Invalid input. Please enter a valid name\n";
        cout << "First name: ";
        getline(cin, spouseFirstName);
        spouseFirstName = capitaliseFirstLetter(spouseFirstName);
    }
    cout << "Middle name (optional): ";
    string spouseMiddleName;
    getline(cin, spouseMiddleName);
    spouseMiddleName = capitaliseFirstLetter(spouseMiddleName);
    while (!isValidString(spouseMiddleName)) {
        if (spouseMiddleName.empty()) {
            break; // allow empty middle name
        }
        cerr << "Invalid input. Please enter a valid name\n";
        cout << "Middle name: ";
        getline(cin, spouseMiddleName);
        spouseMiddleName = capitaliseFirstLetter(spouseMiddleName);
    }
    cout << "Last name: ";
    string spouseLastName;
    getline(cin, spouseLastName);
    spouseLastName = capitaliseFirstLetter(spouseLastName);
    while (!isValidString(spouseLastName)) {
        cerr << "Invalid input. Please enter a valid name\n";
        cout << "Last name: ";
        getline(cin, spouseLastName);
        spouseLastName = capitaliseFirstLetter(spouseLastName);
    }
    cout << "Gender (Male, Female, Other): ";
    string spouseGender;
    getline(cin, spouseGender);
    spouseGender = capitaliseFirstLetter(spouseGender);
    while (!isValidGender(spouseGender)) {
        cerr << "Invalid input. Please enter a valid gender (Male, Female, Other)\n";
        cout << "Gender: ";
        getline(cin, spouseGender);
        spouseGender = capitaliseFirstLetter(spouseGender);
    }
    cout << "Age: ";
    int spouseAge;
    cin >> spouseAge;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (cin.fail() || !isValidAge(spouseAge)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Invalid input. Please enter a valid age\n";
        cout << "Age: ";
        cin >> spouseAge;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cout << "Date of Birth (dd/mm/yyyy): ";
    string spouseDateOfBirth;
    getline(cin, spouseDateOfBirth);
    while (!isValidDateOfBirth(spouseDateOfBirth)) {
        cerr << "Invalid input. Please enter a valid date of birth (dd/mm/yyyy)\n";
        cout << "Date of Birth: ";
        getline(cin, spouseDateOfBirth);
    }
    cout << "ID Number: ";
    string spouseIDNumber;
    getline(cin, spouseIDNumber);
    while (!isValidIdNumber(spouseIDNumber)) {
        cerr << "Invalid input. Please enter a valid ID number\n";
        cout << "ID Number: ";
        getline(cin, spouseIDNumber);
    }
    cout << "Phone Number: ";
    string spousePhoneNumber;
    getline(cin, spousePhoneNumber);
    while (!isValidPhoneNumber(spousePhoneNumber)) {
        if (spousePhoneNumber.empty()){
            break; // allow empty phone number
        }
        cerr << "Invalid input. Please enter a valid phone number\n";
        cout << "Phone Number: ";
        getline(cin, spousePhoneNumber);
    }
    cout << "Email: ";
    string spouseEmailAddress;
    getline(cin, spouseEmailAddress);
    while (!isValidEmailAddress(spouseEmailAddress)) {
        if (spouseEmailAddress.empty()) {
            break; // allow empty email address
        }
        cerr << "Invalid input. Please enter a valid email address\n";
        cout << "Email: ";
        getline(cin, spouseEmailAddress);
    }
    cout << "Marital Status: ";
    string spouseMaritalStatus;
    getline(cin, spouseMaritalStatus);
    spouseMaritalStatus = capitaliseFirstLetter(spouseMaritalStatus);
    while (!isValidMaritalStatus(spouseMaritalStatus)) {
        cerr << "Invalid input. Please enter a valid marital status\n";
        cout << "Marital Status: ";
        getline(cin, spouseMaritalStatus);
        spouseMaritalStatus = capitaliseFirstLetter(spouseMaritalStatus);
    }
    cout << "Occupation: ";
    string spouseOccupation;
    getline(cin, spouseOccupation);
    spouseOccupation = capitaliseFirstLetter(spouseOccupation);
    while (!isValidString(spouseOccupation)) {
        cerr << "Invalid input. Please enter a valid occupation\n";
        cout << "Occupation: ";
        getline(cin, spouseOccupation);
        spouseOccupation = capitaliseFirstLetter(spouseOccupation);
    }
    cout << "Nationality: ";
    string spouseNationality;
    getline(cin, spouseNationality);
    spouseNationality = capitaliseFirstLetter(spouseNationality);
    while (!isValidString(spouseNationality)) {
        cerr << "Invalid input. Please enter a valid nationality\n";
        cout << "Nationality: ";
        getline(cin, spouseNationality);
        spouseNationality = capitaliseFirstLetter(spouseNationality);
    }
    cout << "House Number: ";
    string spouseHouseNumber;
    getline(cin, spouseHouseNumber);
    while (spouseHouseNumber.empty()) {
        cerr << "Invalid input. Please enter a valid house number\n";
        cout << "House Number: ";
        getline(cin, spouseHouseNumber);
    }
    cout << "Street Name";
    string spouseStreetName;
    getline(cin, spouseStreetName);
    spouseStreetName = capitaliseFirstLetter(spouseStreetName);
    while (spouseStreetName.empty()) {
        cerr << "Invalid input. Please enter a valid street name\n";
        cout << "Street Name: ";
        getline(cin, spouseStreetName);
        spouseStreetName = capitaliseFirstLetter(spouseStreetName);
    }
    cout << "Town: ";
    string spouseTown;
    getline(cin, spouseTown);
    spouseTown = capitaliseFirstLetter(spouseTown);
    while (!isValidString(spouseTown)) {
        cerr << "Invalid input. Please enter a valid town\n";
        cout << "Town: ";
        getline(cin, spouseTown);
        spouseTown = capitaliseFirstLetter(spouseTown);
    }
    cout << "City: ";
    string spouseCity;
    getline(cin, spouseCity);
    spouseCity = capitaliseFirstLetter(spouseCity);
    while (!isValidString(spouseCity)) {
        cerr << "Invalid input. Please enter a valid city\n";
        cout << "City: ";
        getline(cin, spouseCity);
        spouseCity = capitaliseFirstLetter(spouseCity);
    }
    cout << "Postal Code: ";
    string spousePostalCode;
    getline(cin, spousePostalCode);
    while (!isValidPostalCode(spousePostalCode)) {
        cerr << "Invalid input. Please enter a valid postal code\n";
        cout << "Postal Code: ";
        getline(cin, spousePostalCode);
    }
    cout << "Province: ";
    string spouseProvince;
    getline(cin, spouseProvince);
    spouseProvince = capitaliseFirstLetter(spouseProvince);
    while (!isValidProvince(spouseProvince)) {
        cerr << "Invalid input. Please enter a valid province\n";
        cout << "Province: ";
        getline(cin, spouseProvince);
        spouseProvince = capitaliseFirstLetter(spouseProvince);
    }
    saveSpouseDetails(Spouse{
        spouseTitle,
        spouseFirstName,
        spouseMiddleName,
        spouseLastName,
        spouseGender,
        spouseAge,
        spouseDateOfBirth,
        spouseIDNumber,
        spousePhoneNumber,
        spouseEmailAddress,
        spouseMaritalStatus,
        spouseOccupation,
        spouseNationality,
        spouseHouseNumber,
        spouseStreetName,
        spouseTown,
        spouseCity,
        spousePostalCode,
        spouseProvince
    });
}

// Function to open a student account
void openStudentAccount() {
    cout << "Opening a Student Account\n";
    cout << "Title: ";
    string title;
    getline(cin, title);
    title = capitaliseFirstLetter(title);
    while (!isValidTitle(title)) {
        cerr << "Invalid input. Please enter a valid title (Mr, Ms, Mrs, Miss, Dr, Prof)\n";
        cout << "Title: ";
        getline(cin, title);
        title = capitaliseFirstLetter(title);
    }
    cout << "First name: ";
    string firstName;
    getline(cin, firstName);
    firstName = capitaliseFirstLetter(firstName);
    while (!isValidString(firstName)) {
        cerr << "Invalid input. Please enter a valid name\n";
        cout << "First name: ";
        getline(cin, firstName);
        firstName = capitaliseFirstLetter(firstName);
    }
    cout << "Middle name: ";
    string middleName;
    getline(cin, middleName);
    middleName = capitaliseFirstLetter(middleName);
    while (!isValidString(middleName)) {
        if (middleName.empty()) {
            break; // allow blank middle name
        } 
        cerr << "Invalid input. Please enter a valid name\n";
        cout << "Middle name: ";
        getline(cin, middleName);
        middleName = capitaliseFirstLetter(middleName);
    }
    cout << "Last name: ";
    string lastName;
    getline(cin, lastName);
    lastName = capitaliseFirstLetter(lastName);
    while (!isValidString(lastName)) {
        cerr << "Invalid input. Please enter a valid name\n";
        cout << "Last name: ";
        getline(cin, lastName);
        lastName = capitaliseFirstLetter(lastName);
    }
    cout << "Gender: ";
    string gender;
    getline(cin, gender);
    gender = capitaliseFirstLetter(gender);
    while (!isValidGender(gender)) {
        cerr << "Invalid input. Please enter a valid gender (Male,Female or Other)\n";
        cout << "Gender: ";
        getline(cin, gender);
        gender = capitaliseFirstLetter(gender);
    }
    cout << "Age: ";
    int age;
    cin >> age;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (cin.fail() || !isValidAge(age)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Invalid input. Please enter a valid age\n";
        cout << "Age: ";
        cin >> age;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cout << "Date of birth: ";
    string dateOfBirth;
    getline(cin, dateOfBirth);
    while (!isValidDateOfBirth(dateOfBirth)) {
        cerr << "Invalid input. Please enter a valid date of birth (dd/mm/yyyy)\n";
        cout << "Date of birth: ";
        getline(cin, dateOfBirth);
    }
    cout << "ID number: ";
    string idNumber;
    getline(cin, idNumber);
    while (!isValidIdNumber(idNumber)) {
        cerr << "Invalid input. Please enter a valid ID number\n";
        cout << "ID number: ";
        getline(cin, idNumber);
    }
    cout << "Phone number: ";
    string phoneNumber;
    getline(cin, phoneNumber);
    while (!isValidPhoneNumber(phoneNumber)) {
        if (phoneNumber.empty()) {
            break; // allow empty phone number
        }
        cerr << "Invalid input. Please enter a valid phone number\n";
        cout << "Phone number: ";
        getline(cin, phoneNumber);
    }
    cout << "Email address: ";
    string emailAddress;
    getline(cin, emailAddress);
    while (!isValidEmailAddress(emailAddress)) {
        if (emailAddress.empty()) {
            break; // allow empty email address
        }
        cerr << "Invalid input. Please enter a valid email address\n";
        cout << "Email address: ";
        getline(cin, emailAddress);
    }
    cout << "Marital status: ";
    string maritalStatus;
    getline(cin, maritalStatus);
    maritalStatus = capitaliseFirstLetter(maritalStatus);
    while (!isValidMaritalStatus(maritalStatus)) {
        cerr << "Invalid input. Please enter a valid marital status (Single, Married, Divorced, Widowed, Separated)\n";
        cout << "Marital status: ";
        getline(cin, maritalStatus);
        maritalStatus = capitaliseFirstLetter(maritalStatus);
    }
    cout << "Occupation: ";
    string occupation;
    getline(cin, occupation);
    occupation = capitaliseFirstLetter(occupation);
    while (!isValidString(occupation)) {
        if (occupation.empty()) {
            break; // allow empty occupation
        }
        cerr << "Invalid input. Please enter a valid occupation\n";
        cout << "Occupation: ";
        getline(cin, occupation);
        occupation = capitaliseFirstLetter(occupation);
    }
    cout << "Nationality: ";
    string nationality;
    getline(cin, nationality);
    nationality = capitaliseFirstLetter(nationality);
    while (!isValidString(nationality)) {
        cerr << "Invalid input. Please enter a valid nationality\n";
        getline(cin, nationality);
        nationality = capitaliseFirstLetter(nationality);
    }
    cout << "House number: ";
    string houseNumber;
    getline(cin, houseNumber);
    while (houseNumber.empty()) {
        cerr << "Invalid input. Please enter a valid house number\n";
        getline(cin, houseNumber);
    }
    cout << "Street name: ";
    string streetName;
    getline(cin, streetName);
    streetName = capitaliseFirstLetter(streetName);
    while (streetName.empty()) {
        cerr << "Invalid input. Please enter a valid street name\n";
        getline(cin, streetName);
        streetName = capitaliseFirstLetter(streetName);
    }
    cout << "Town: ";
    string town;
    getline(cin, town);
    town = capitaliseFirstLetter(town);
    while (!isValidString(town)) {
        cerr << "Invalid input. Please enter a valid town\n";
        cout << "Town: ";
        getline(cin, town);
        town = capitaliseFirstLetter(town);
    }
    cout << "City: ";
    string city;
    getline(cin, city);
    city = capitaliseFirstLetter(city);
    while (!isValidString(city)) {
        cerr << "Invalid input. Please enter a valid city\n";
        cout << "City: ";
        getline(cin, city);
        city = capitaliseFirstLetter(city);
    }
    cout << "Postal code: ";
    string postCode;
    getline(cin, postCode);
    while (!isValidPostalCode(postCode)) {
        cerr << "Invalid input. Please enter a valid postal code\n";
        cout << "Postal code: ";
        getline(cin, postCode);
    }
    cout << "Province: ";
    string province;
    getline(cin, province);
    province = capitaliseFirstLetter(province);
    while (!isValidProvince(province)) {
        cerr << "Invalid input. Please enter a valid province\n";
        cout << "Province: ";
        getline(cin, province);
        province = capitaliseFirstLetter(province);
    }
    if (maritalStatus == "Married") {
        addSpouseDetails();
    } else {
    saveClientDetails(Client{
        title, 
        firstName, 
        middleName, 
        lastName, 
        gender, 
        age, 
        dateOfBirth, 
        idNumber, 
        phoneNumber, 
        emailAddress, 
        maritalStatus, 
        occupation, 
        nationality, 
        houseNumber, 
        streetName, 
        town, 
        city, 
        postCode, 
        province
    });
    cout << "Client details saved successfully.\n";
    }
}
// Function for student account
void studentAccount() {
    cout << "Student Account\n";
    cout << "1. Open a Student Account.\n";
    cout << "2. Balance Enquiry.\n";
    cout << "3. Deposit.\n";
    cout << "4. Withdraw.\n";
    cout << "5. Quit.\n";
    cout << "Please select an option: ";
    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (cin.fail() || choice < 1 || choice > 5) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Invalid input.\n";
        cout << "1. Open a Student Account.\n";
        cout << "2. Balance Enquiry.\n";
        cout << "3. Deposit.\n";
        cout << "4. Withdraw.\n";
        cout << "5. Quit.\n";
        cout << "Please select an option: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    } if (choice == 1) {
        openStudentAccount();
    } if (choice == 2) {
        cout << "Balance Enquiry\n";
    } if (choice == 3) {
        cout << "Deposit\n";
    } if (choice == 4) {
        cout << "Withdraw\n";
    } if (choice == 5) {
        cout << "Exiting the program. Goodbye!\n";
        exit(0);
    }
    }
// Function for investments
void investments() {
    cout << "Investments\n";
    cout << "1. Rapid Investment and Growth Account (RIGA).\n";
    cout << "2. Standard Investment and Growth Account (SIGA).\n";
    cout << "3. Unit Trusts.\n";
    cout << "4. Fixed Deposits.\n";
    cout << "5. Treasury Bills.\n";
    cout << "6. Quit.\n";
    cout << "Please select an account: ";
    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (cin.fail() || choice < 1 || choice > 6) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Invalid input.\n";
        cout << "1. Rapid Investment and Growth Account (RIGA).\n";
        cout << "2. Standard Investment and Growth Account (SIGA).\n";
        cout << "3. Unit Trusts.\n";
        cout << "4. Fixed Deposits.\n";
        cout << "5. Treasury Bills.\n";
        cout << "6. Quit.\n";
        cout << "Please select an account: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    if (choice == 1) {
        cout << "Rapid Investment and Growth Account (RIGA)\n";
    } if (choice == 2) {
        cout << "Standard Investment and Growth Account (SIGA)\n";
    } if (choice == 3) {
        cout << "Unit Trusts\n";
    } if (choice == 4) {
        cout << "Fixed Deposits\n";
    } if (choice == 5) {
        cout << "Treasury Bills\n";
    } if (choice == 6) {
        cout << "Exiting the program. Goodbye!\n";
        exit(0);
    }
}
// Function for credit
void credit() {
    cout << "Credit\n";
    cout << "1. Personal Loans.\n";
    cout << "2. Credit Cards.\n";
    cout << "3. Business Loans.\n";
    cout << "4. Quit.\n";
    cout << "Please select an account: ";
    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (cin.fail() || choice < 1 || choice > 4) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Invalid input.\n";
        cout << "1. Personal Loans.\n";
        cout << "2. Credit Cards.\n";
        cout << "3. Business Loans.\n";
        cout << "4. Quit.\n";
        cout << "Please select an account: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    if (choice == 1) {
        cout << "Personal Loans\n";
    } if (choice == 2) {
        cout << "Credit Cards\n";
    } if (choice == 3) {
        cout << "Business Loans\n";
    } if (choice == 4) {
        cout << "Exiting the program. Goodbye!\n";
        exit(0);
    }
}
// Function to update client details
void updateClientDetails() {
    cout << "Updating client details\n";
    cout << "Enter the ID number of the client to update\n";
    cout << "ID Number: ";
    string idNumber;
    getline(cin, idNumber);
    while (!isValidIdNumber(idNumber)) {
        cerr << "Invalid input. Please enter a valid ID number\n";
        cout << "ID Number: ";
        getline(cin, idNumber);
    }
    ifstream inFile("users.txt");
    if (!inFile.is_open()) {
        cerr << "Error opening user file.\n";
        return;
    }
    vector<string> lines;
    string line;
    bool found = false;
    while (getline(inFile, line)) {
        lines.push_back(line);
    }
    inFile.close();
    ofstream outFile("users.txt");
    if (!outFile.is_open()) {
        cerr << "Error opening file for writing.\n";
        return;
    }
    for (size_t i = 0; i < lines.size(); ++i) {
        if (lines[i].find("ID Number: " + idNumber) != string::npos) {
            found = true;
            cout << "Client details found. Please enter new details.\n";
            // Skip current details
            while (i < lines.size() && lines[i] != "----------------------------------------") {
                ++i;
            }
            // Skip next line
            ++i;
            // Get new details from user
            cout << "Title: ";
            string title;
            getline(cin, title);
            title = capitaliseFirstLetter(title);
            while (!isValidTitle(title)) {
                cerr << "Invalid input. Please enter a valid title (Mr, Ms, Mrs, Miss, Dr, Prof)\n";
                cout << "Title: ";
                getline(cin, title);
                title = capitaliseFirstLetter(title);
            }
            cout << "First Name: ";
            string firstName;
            getline(cin, firstName);
            firstName = capitaliseFirstLetter(firstName);
            while (!isValidString(firstName)) {
                cerr << "Invalid input. Please enter a valid first name\n";
                cout << "First Name: ";
                getline(cin, firstName);
                firstName = capitaliseFirstLetter(firstName);
            }
            cout << "Middle Name: ";
            string middleName;
            getline(cin, middleName);
            middleName = capitaliseFirstLetter(middleName);
            while (!isValidString(middleName)) {
                if (middleName.empty()) {
                    break; // allow empty middle name
                }
                cerr << "Invalid input. Please enter a valid middle name\n";
                cout << "Middle Name: ";
                getline(cin, middleName);
                middleName = capitaliseFirstLetter(middleName);
            }
            cout << "Last Name: ";
            string lastName;
            getline(cin, lastName);
            lastName = capitaliseFirstLetter(lastName);
            while (!isValidString(lastName)) {
                cerr << "Invalid input. Please enter a valid last name\n";
                cout << "Last Name: ";
                getline(cin, lastName);
                lastName = capitaliseFirstLetter(lastName);
            }
            cout << "Gender: ";
            string gender;
            getline(cin, gender);
            gender = capitaliseFirstLetter(gender);
            while (!isValidGender(gender)) {
                cerr << "Invalid input. Please enter a valid gender (Male, Female, or Other)\n";
                cout << "Gender: ";
                getline(cin, gender);
                gender = capitaliseFirstLetter(gender);
            }
            cout << "Age: ";
            int age;
            cin >> age;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            while (cin.fail() || !isValidAge(age)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cerr << "Invalid input. Please enter a valid age\n";
                cout << "Age: ";
                cin >> age;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

            }
            cout << "Date of Birth: ";
            string dateOfBirth;
            getline(cin, dateOfBirth);
            while (!isValidDateOfBirth(dateOfBirth)) {
                cerr << "Invalid input. Please enter a valid date of birth\n";
                cout << "Date of Birth: ";
                getline(cin, dateOfBirth);
            }
            cout << "ID Number: ";
            getline(cin, idNumber);
            while (!isValidIdNumber(idNumber)) {
                cerr << "Invalid input. Please enter a valid ID number\n";
                cout << "ID Number: ";
                getline(cin, idNumber);
            }
            cout << "Phone Number: ";
            string phoneNumber;
            getline(cin, phoneNumber);
            while (!isValidPhoneNumber(phoneNumber)) {
                if (phoneNumber.empty()) {
                    break; // allow empty phone number
                }
                cerr << "Invalid input. Please enter a valid phone number\n";
                cout << "Phone Number: ";
                getline(cin, phoneNumber);
            }
            cout << "Email Address: ";
            string emailAddress;
            while (!isValidEmailAddress(emailAddress)) {
                if (emailAddress.empty()) {
                    break; // allow empty email address
                }
                cerr << "Invalid input. Please enter a valid email address\n";
                cout << "Email Address: ";
                getline(cin, emailAddress);
            }
            cout << "Marital Status: ";
            string maritalStatus;
            getline(cin, maritalStatus);
            maritalStatus = capitaliseFirstLetter(maritalStatus);
            while (!isValidMaritalStatus(maritalStatus)) {
                cerr << "Invalid input. Please enter a valid marital status (Single, Married, Divorced, Widowed, Separated)\n";
                cout << "Marital Status: ";
                getline(cin, maritalStatus);
                maritalStatus = capitaliseFirstLetter(maritalStatus);
            }
            cout << "Occupation: ";
            string occupation;
            getline(cin, occupation);
            occupation = capitaliseFirstLetter(occupation);
            while (!isValidString(occupation)) {
                cerr << "Invalid input. Please enter a valid occupation\n";
                cout << "Occupation: ";
                getline(cin, occupation);
                occupation = capitaliseFirstLetter(occupation);
            }
            cout << "Nationality: ";
            string nationality;
            getline(cin, nationality);
            nationality = capitaliseFirstLetter(nationality);
            while (!isValidString(nationality)) {
                cerr << "Invalid input. Please enter a valid nationality\n";
                cout << "Nationality: ";
                getline(cin, nationality);
                nationality = capitaliseFirstLetter(nationality);
            }
            cout << "House Number: ";
            string houseNumber;
            getline(cin, houseNumber);
            while (houseNumber.empty()) {
                cerr << "Invalid input. Please enter a valid house number\n";
                cout << "House Number: ";
                getline(cin, houseNumber);
            }
            cout << "Street Name: ";
            string streetName;
            getline(cin, streetName);
            streetName = capitaliseFirstLetter(streetName);
            while (streetName.empty()) {
                cerr << "Invalid input. Please enter a valid street name\n";
                cout << "Street Name: ";
                getline(cin, streetName);
                streetName = capitaliseFirstLetter(streetName);
            }
            cout << "Town: ";
            string town;
            getline(cin, town);
            town = capitaliseFirstLetter(town);
            while (!isValidString(town)) {
                cerr << "Invalid input. Please enter a valid town\n";
                cout << "Town: ";
                getline(cin, town);
                town = capitaliseFirstLetter(town);
            }
            cout << "City: ";
            string city;
            getline(cin, city);
            city = capitaliseFirstLetter(city);
            while (isValidString(city)) {
                cerr << "Invalid input. Please enter a valid city\n";
                getline(cin, city);
                city = capitaliseFirstLetter(city);
            }
            cout << "Postal Code: ";
            string postalCode;
            getline(cin, postalCode);
            while (!isValidPostalCode(postalCode)) {
                cerr << "Invalid input. Please enter a valid postal code\n";
                cout << "Postal Code: ";
                getline(cin, postalCode);
            }
            cout << "Province: ";
            string province;
            getline(cin, province);
            province = capitaliseFirstLetter(province);
            while (!isValidProvince(province)) {
                cerr << "Invalid input. Please enter a valid province\n";
                getline(cin, province);
                province = capitaliseFirstLetter(province);
            }
            cout << "-----------------------------------------\n";
            outFile << "Title: " << title << "\n";
            outFile << "First Name: " << firstName << "\n";
            outFile << "Middle Name: " << middleName << "\n";
            outFile << "Last Name: " << lastName << "\n";
            outFile << "Gender: " << gender << "\n";
            outFile << "Age: " << age << "\n";
            outFile << "Date of Birth: " << dateOfBirth << "\n";
            outFile << "ID Number: " << idNumber << "\n";
            outFile << "Phone Number: " << phoneNumber << "\n";
            outFile << "Email Address: " << emailAddress << "\n";
            outFile << "Marital Status: " << maritalStatus << "\n";
            outFile << "Occupation: " << occupation << "\n";
            outFile << "Nationality: " << nationality << "\n";
            outFile << "House Number: " << houseNumber << "\n";
            outFile << "Street Name: " << streetName << "\n";
            outFile << "Town: " << town << "\n";
            outFile << "City: " << city << "\n";
            outFile << "Postal Code: " << postalCode << "\n";
            outFile << "Province: " << province << "\n";
            outFile << "-----------------------------------------\n";
            outFile.close();
            cout << "User details updated successfully.\n";
            return;
        }
    }
    if (!found) {
        cout << "Client with ID number " << idNumber << " not found.\n";
        return;
    }
}
// Function to view user details
void viewClientDetails() {
    cout << "Enter user ID number to view details: ";
    string identity;
    getline(cin, identity);

    ifstream inFile("users.txt");
    if (!inFile.good()) {
        cerr << "Error opening file.\n";
        return;
    }

    string line;
    bool found = false;
    std::vector<std::string> record;

    while (getline(inFile, line)) {
        if (line == "-----------------------------------------") {
            // End of a record. Check if it contains the target ID.
            bool hasId = false;
            for (const auto& l : record) {
                if (l.find("ID Number: " + identity) != string::npos) {
                    hasId = true;
                    break;
                }
            }
            if (hasId) {
                cout << "User details found:\n";
                for (const auto& l : record) {
                    cout << l << "\n";
                }
                cout << "-----------------------------------------\n";
                found = true;
                break;
            }
            record.clear();
        } else {
            record.push_back(line);
        }
    }

    // In case the file doesn't end with a separator, also check the last buffered record
    if (!found && !record.empty()) {
        bool hasId = false;
        for (const auto& l : record) {
            if (l.find("ID Number: " + identity) != string::npos) {
                hasId = true;
                break;
            }
        }
        if (hasId) {
            cout << "User details found:\n";
            for (const auto& l : record) {
                cout << l << "\n";
            }
            cout << "-----------------------------------------\n";
            found = true;
        }
    }

    if (!found) {
        cerr << "User not found.\n";
    }

    inFile.close();
}


// Function for opening a savings account
void openSavingsAccount() {
    cout << "Opening a Savings Account\n";
    cout << "Title: ";
    string title;
    getline(cin, title);
    title = capitaliseFirstLetter(title);
    while (!isValidTitle(title)) {
        cerr << "Invalid input. Please enter a valid title (Mr, Ms, Mrs, Miss, Dr, Prof)\n";
        cout << "Title: ";
        getline(cin, title);
        title = capitaliseFirstLetter(title);
    }
    cout << "First Name: ";
    string firstName;
    getline(cin, firstName);
    firstName = capitaliseFirstLetter(firstName);
    while (!isValidString(firstName)) {
        cerr << "Invalid input. Please enter a valid first name\n";
        cout << "First Name: ";
        getline(cin, firstName);
        firstName = capitaliseFirstLetter(firstName);
    }
    cout << "Middle Name: ";
    string middleName;
    getline(cin, middleName);
    middleName = capitaliseFirstLetter(middleName);
    while (!isValidString(middleName)) {
        if (middleName.empty()) {
            break; // allow blank middle name
        }
        cerr << "Invalid input. Please enter a valid middle name\n";
        cout << "Middle Name: ";
        getline(cin, middleName);
        middleName = capitaliseFirstLetter(middleName);
    }
    cout << "Last Name: ";
    string lastName;
    getline(cin, lastName);
    lastName = capitaliseFirstLetter(lastName);
    while (!isValidString(lastName)) {
        cerr << "Invalid input. Please enter a valid last name\n";
        cout << "Last Name: ";
        getline(cin, lastName);
        lastName = capitaliseFirstLetter(lastName);
    }
    cout << "Gender: ";
    string gender;
    getline(cin, gender);
    gender = capitaliseFirstLetter(gender);
    while (!isValidGender(gender)) {
        cerr << "Invalid input. Please enter a valid gender (Male, Female, Other)\n";
        cout << "Gender: ";
        getline(cin, gender);
        gender = capitaliseFirstLetter(gender);
    }
    cout << "Age: ";
    int age;
    cin >> age;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (cin.fail() || !isValidAge(age)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Invalid input. Please enter a valid age between 18 and 120\n";
        cout << "Age: ";
        cin >> age;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cout << "Date of Birth (dd/mm/yyyy): ";
    string dateOfBirth;
    getline(cin, dateOfBirth);
    while (!isValidDateOfBirth(dateOfBirth)) {
        cerr << "Invalid date of birth. Please enter a valid date of birth (dd/mm/yyyy)\n";
        cout << "Date of Birth (dd/mm/yyyy): ";
        getline(cin, dateOfBirth);
    }
    cout << "ID Number: ";
    string idNumber;
    getline(cin, idNumber);
    while (!isValidIdNumber(idNumber)) {
        cerr << "Invalid ID number. Please enter a valid ID number\n";
        cout << "ID Number: ";
        getline(cin, idNumber);
    }
    cout << "Phone Number: ";
    string phoneNumber;
    getline(cin, phoneNumber);
    while (!isValidPhoneNumber(phoneNumber)) {
        if (phoneNumber.empty()) {
            break; // allow empty phone number
        }
        cerr << "Invalid phone number. Please enter a valid phone number\n";
        cout << "Phone Number: ";
        getline(cin, phoneNumber);
    }
    cout << "Email Address: ";
    string emailAddress;
    getline(cin, emailAddress);
    while (!isValidEmailAddress(emailAddress)) {
        if (emailAddress.empty()) {
            break; // allow empty email address
        } 
        cerr << "Invalid email address. Please enter a valid email address\n";
        cout << "Email Address: ";
        getline(cin, emailAddress);
    }
    cout << "Marital Status: ";
    string maritalStatus;
    getline(cin, maritalStatus);
    maritalStatus = capitaliseFirstLetter(maritalStatus);
    while (!isValidMaritalStatus(maritalStatus)) {
        cerr << "Invalid input. Please enter a valid marital status (Single, Married, Divorced, Widowed, Separated)\n";
        cout << "Marital Status: ";
        getline(cin, maritalStatus);
        maritalStatus = capitaliseFirstLetter(maritalStatus);
    }
    cout << "Occupation: ";
    string occupation;
    getline(cin, occupation);
    occupation = capitaliseFirstLetter(occupation);
    while (!isValidString(occupation)) {
        cerr << "Invalid input. Please enter a valid occupation\n";
        cout << "Occupation: ";
        getline(cin, occupation);
        occupation = capitaliseFirstLetter(occupation);
    }
    cout << "Nationality: ";
    string nationality;
    getline(cin, nationality);
    nationality = capitaliseFirstLetter(nationality);
    while (!isValidString(nationality)) {
        cerr << "Invalid input. Please enter a valid nationality\n";
        cout << "Nationality: ";
        getline(cin, nationality);
        nationality = capitaliseFirstLetter(nationality);
    }
    cout << "House Number: ";
    string houseNumber;
    getline(cin, houseNumber);
    while (houseNumber.empty()) {
        cerr << "Invalid input. Please enter a valid house number\n";
        cout << "House Number: ";
        getline(cin, houseNumber);
    }
    cout << "Street Name: ";
    string streetName;
    getline(cin, streetName);
    streetName = capitaliseFirstLetter(streetName);
    while (streetName.empty()) {
        cerr << "Invalid input. Please enter a valid street name\n";
        cout << "Street Name: ";
        getline(cin, streetName);
        streetName = capitaliseFirstLetter(streetName);
    }
    cout << "Town: ";
    string town;
    getline(cin, town);
    town = capitaliseFirstLetter(town);
    while (!isValidString(town)) {
        cerr << "Invalid input. Please enter a valid town\n";
        cout << "Town: ";
        getline(cin, town);
        town = capitaliseFirstLetter(town);
    }
    cout << "City: ";
    string city;
    getline(cin, city);
    city = capitaliseFirstLetter(city);
    while (!isValidString(city)) {
        cerr << "Invalid input. Please enter a valid city\n";
        cout << "City: ";
        getline(cin, city);
        city = capitaliseFirstLetter(city);
    }
    cout << "Postal Code: ";
    string postalCode;
    getline(cin, postalCode);
    while (!isValidPostalCode(postalCode)) {
        cerr << "Invalid input. Please enter a valid postal code\n";
        cout << "Postal Code: ";
        getline(cin, postalCode);
    }
    cout << "Province: ";
    string province;
    getline(cin, province);
    province = capitaliseFirstLetter(province);
    while (!isValidProvince(province)) {
        cerr << "Invalid input. Please enter a valid province\n";
        cout << "Province: ";
        getline(cin, province);
        province = capitaliseFirstLetter(province);
    }
    if (maritalStatus == "Married") {
        addSpouseDetails();
    }
    saveClientDetails(Client{
        title, 
        firstName, 
        middleName, 
        lastName, 
        gender, 
        age, 
        dateOfBirth, 
        idNumber, 
        phoneNumber, 
        emailAddress, 
        maritalStatus, 
        occupation, 
        nationality, 
        houseNumber, 
        streetName, 
        town, 
        city, 
        postalCode, 
        province});
    cout << "Savings account for " << firstName << " " << lastName << " opened successfully.\n";
}
// Function for opening a save lite account
void openSaveLiteAccount() {
    cout << "Opening a Save Lite Account\n";
    cout << "Title: ";
    string title;
    getline(cin, title);
    title = capitaliseFirstLetter(title);
    while (!isValidTitle(title)) {
        cerr << "Invalid input. Please enter a valid title (Mr, Ms, Mrs, Miss, Dr, Prof)\n";
        cout << "Title: ";
        getline(cin, title);
        title = capitaliseFirstLetter(title);
    }
    cout << "First Name: ";
    string firstName;
    getline(cin, firstName);
    firstName = capitaliseFirstLetter(firstName);
    while (!isValidString(firstName)) {
        cerr << "Invalid input. Please enter a valid first name\n";
        cout << "First Name: ";
        getline(cin, firstName);
        firstName = capitaliseFirstLetter(firstName);
    }
    cout << "Middle Name: ";
    string middleName;
    getline(cin, middleName);
    middleName = capitaliseFirstLetter(middleName);
    while (!isValidString(middleName)) {
        if (middleName.empty()) {
            break; // allow empty middle name
        }
        cerr << "Invalid input. Please enter a valid middle name\n";
        cout << "Middle Name: ";
        getline(cin, middleName);
        middleName = capitaliseFirstLetter(middleName);
    }
    cout << "Last Name: ";
    string lastName;
    getline(cin, lastName);
    lastName = capitaliseFirstLetter(lastName);
    while (!isValidString(lastName)) {
        cerr << "Invalid input. Please enter a valid last name\n";
        cout << "Last Name: ";
        getline(cin, lastName);
        lastName = capitaliseFirstLetter(lastName);

    }
    cout << "Gender: ";
    string gender;
    getline(cin, gender);
    gender = capitaliseFirstLetter(gender);
    while (!isValidGender(gender)) {
        cerr << "Invalid input. Please enter a valid gender (Male, Female, Other)\n";
        cout << "Gender: ";
        getline(cin, gender);
        gender = capitaliseFirstLetter(gender);
    }
    cout << "Age: ";
    int age;
    cin >> age;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (cin.fail() || !isValidAge(age)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Invalid input. Please enter a valid age\n";
        cout << "Age: ";
        cin >> age;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    cout << "Date of Birth: ";
    string dateOfBirth;
    getline(cin, dateOfBirth);
    while (!isValidDateOfBirth(dateOfBirth)) {
        cerr << "Invalid input. Please enter a valid date of birth\n";
        cout << "Date of Birth: ";
        getline(cin, dateOfBirth);
    }
    cout << "ID Number: ";   
    string idNumber;
    getline(cin, idNumber);
    while (!isValidIdNumber(idNumber)) {
        cerr << "Invalid input. Please enter a valid ID number\n";
        cout << "ID Number: ";
        getline(cin, idNumber);
    }
    cout << "Phone Number: ";
    string phoneNumber;
    getline(cin, phoneNumber);
    while (!isValidPhoneNumber(phoneNumber)) {
        cerr << "Invalid input. Please enter a valid phone number\n";
        cout << "Phone Number: ";
        getline(cin, phoneNumber);
    }
    cout << "Email Address: ";
    string emailAddress;
    getline(cin, emailAddress);
    while (!isValidEmailAddress(emailAddress)) {
        if (emailAddress.empty()) {
            break; // allow empty email address
        }
        cerr << "Invalid input. Please enter a valid email address\n";
        cout << "Email Address: ";
        getline(cin, emailAddress);
    }
    cout << "Marital Status (Single, Married, Divorced, Widowed, Separated): ";
    string maritalStatus;
    getline(cin, maritalStatus);
    maritalStatus = capitaliseFirstLetter(maritalStatus);
    while (!isValidMaritalStatus(maritalStatus)) {
        cerr << "Invalid input. Please enter a valid marital status (Single, Married, Divorced, Widowed, Separated)\n";
        cout << "Marital Status: ";
        getline(cin, maritalStatus);
        maritalStatus = capitaliseFirstLetter(maritalStatus);
    }
    cout << "Occupation: ";
    string occupation;
    getline(cin, occupation);
    occupation = capitaliseFirstLetter(occupation);
    while (!isValidString(occupation)) {
        cerr << "Invalid input. Please enter a valid occupation\n";
        cout << "Occupation: ";
        getline(cin, occupation);
        occupation = capitaliseFirstLetter(occupation);
    }
    cout << "Nationality: ";
    string nationality;
    getline(cin, nationality);
    nationality = capitaliseFirstLetter(nationality);
    while (!isValidString(nationality)) {
        cerr << "Invalid input. Please enter a valid nationality\n";
        cout << "Nationality: ";
        getline(cin, nationality);
        nationality = capitaliseFirstLetter(nationality);

    }
    cout << "House Number: ";
    string houseNumber;
    getline(cin, houseNumber);
    while (houseNumber.empty()) {
        cerr << "Invalid input. Please enter a valid house number\n";
        cout << "House Number: ";
        getline(cin, houseNumber);
    }
    cout << "Street Name: ";
    string streetName;
    getline(cin, streetName);
    streetName = capitaliseFirstLetter(streetName);
    while (streetName.empty()) {
        cerr << "Invalid input. Please enter a valid street name\n";
        cout << "Street Name: ";
        getline(cin, streetName);
        streetName = capitaliseFirstLetter(streetName);
    }
    cout << "Town: ";
    string town;
    getline(cin, town);
    town = capitaliseFirstLetter(town);
    while (!isValidString(town)) {
        cerr << "Invalid input. Please enter a valid town\n";
        cout << "Town: ";
        getline(cin, town);
        town = capitaliseFirstLetter(town);

    }
    cout << "City: ";
    string city;
    getline(cin, city);
    city = capitaliseFirstLetter(city);
    while (!isValidString(city)) {
        cerr << "Invalid input. Please enter a valid city\n";
        cout << "City: ";
        getline(cin, city);
        city = capitaliseFirstLetter(city);
    }
    cout << "Postal Code: ";
    string postalCode;
    getline(cin, postalCode);
    while (!isValidPostalCode(postalCode)) {
        cerr << "Invalid input. Please enter a valid postal code\n";
        cout << "Postal Code: ";
        getline(cin, postalCode);
    }
    cout << "Province: ";
    string province;
    getline(cin, province);
    province = capitaliseFirstLetter(province);
    while (!isValidProvince(province)) {
        cerr << "Invalid input. Please enter a valid province (Eastern Cape, Free State, Gauteng, KwaZulu-Natal, Limpopo, Mpumalanga, Northern Cape, North East, North West, Western Cape)\n";
        cout << "Province: ";
        getline(cin, province);
        province = capitaliseFirstLetter(province);
    }
    cout << "Save-Lite account for " << firstName << " " << lastName << " opened successfully.\n";
    saveClientDetails(Client{
        title, 
        firstName, 
        middleName, 
        lastName, 
        gender, 
        age, 
        dateOfBirth, 
        idNumber, 
        phoneNumber, 
        emailAddress, 
        maritalStatus, 
        occupation, 
        nationality, 
        houseNumber, 
        streetName, 
        town, 
        city, 
        postalCode, 
        province});
    cout << "Client details saved successfully.\n";
}

// Function for savings account
void savingsAccount() {
    cout << "Savings Account\n";
    cout << "1. Open a Savings Account.\n";
    cout << "2. Balance Enquiry.\n";
    cout << "3. Deposit.\n";
    cout << "4. Withdraw.\n";
    cout << "5. Quit.\n";
    cout << "Please select an option: ";
    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (cin.fail() || choice < 1 || choice > 5) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Invalid input.\n";
        cout << "1. Open a Savings Account.\n";
        cout << "2. Balance Enquiry.\n";
        cout << "3. Deposit.\n";
        cout << "4. Withdraw.\n";
        cout << "5. Quit.\n";
        cout << "Please select an option: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    } if (choice == 1) {
        openSavingsAccount();
    } if (choice == 2) {
        cout << "Balance Enquiry\n";
    } if (choice == 3) {
        cout << "Deposit\n";
    } if (choice == 4) {
        cout << "Withdraw\n";
    } if (choice == 5) {
        cout << "Exiting the program. Goodbye!\n";
        exit(0);
    }
}
// Function for save lite account
void saveLiteAccount() {
    cout << "Save Lite Account\n";
    cout << "1. Open a Save Lite Account.\n";
    cout << "2. Balance Enquiry.\n";
    cout << "3. Deposit.\n";
    cout << "4. Withdraw.\n";
    cout << "5. Quit.\n";
    cout << "Please select an option: ";
    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (cin.fail() || choice < 1 || choice > 5) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Invalid input.\n";
        cout << "1. Open a Save Lite Account.\n";
        cout << "2. Balance Enquiry.\n";
        cout << "3. Deposit.\n";
        cout << "4. Withdraw.\n";
        cout << "5. Quit.\n";
        cout << "Please select an option: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    } if (choice == 1) {
        openSaveLiteAccount();
    } if (choice == 2) {
        cout << "Balance Enquiry\n";
    } if (choice == 3) {
        cout << "Deposit\n";
    } if (choice == 4) {
        cout << "Withdraw\n";
    } if (choice == 5) {
        cout << "Exiting the program. Goodbye!\n";
        exit(0);
    }
}

// Function to show personal accounts
void personalAccounts() {
    cout << "Personal Accounts\n";
    cout << "1. Savings Account.\n";
    cout << "2. Save Lite Account.\n";
    cout << "3. Student Account.\n";
    cout << "4. Current Account.\n";
    cout << "5. Cheque Account.\n";
    cout << "6. Gold Account.\n";
    cout << "7. Platinum Account.\n";
    cout << "8. Quit.\n";
    cout << "Please select an account: ";
    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (cin.fail() || choice < 1 || choice > 8) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Invalid input.\n";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    } if (choice == 1) {
        savingsAccount();
    } if (choice == 2) {
        saveLiteAccount();
    } if (choice == 3) {
        studentAccount();
    } if (choice == 4) {
        //currentAccount();
    } if (choice == 5) {
        cout << "Cheque Account\n";
    } if (choice == 6) {
        cout << "Gold Account\n";
    } if (choice == 7) {
        cout << "Platinum Account\n";
    } if (choice == 8) {
        cout << "Exiting the program. Goodbye!\n";
        exit(0);
    }
    }
// Function to show business accounts
void businessAccounts() {
    cout << "Business Accounts\n";
    cout << "1. Micro Business Account.\n";
    cout << "2. Small Business Account.\n";
    cout << "3. Medium Business Account.\n";
    cout << "4. Large Business Account.\n";
    cout << "5. Merchant Account.\n";
    cout << "6. Corporate Account.\n";
    cout << "7. Master merchant Account.\n";
    cout << "8. Marcopolo Account.\n";
    cout << "9. Globalist Account.\n";
    cout << "10. Quit.\n";
    cout << "Please select an account: ";
    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (cin.fail() || choice < 1 || choice > 10) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Invalid input.\n";
        cout << "1. Micro Business Account.\n";
        cout << "2. Small Business Account.\n";
        cout << "3. Medium Business Account.\n";
        cout << "4. Large Business Account.\n";
        cout << "5. Merchant Account.\n";
        cout << "6. Corporate Account.\n";
        cout << "7. Master merchant Account.\n";
        cout << "8. Marcopolo Account.\n";
        cout << "9. Globalist Account.\n";
        cout << "10. Quit.\n";
        cout << "Please select an account: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    } if (choice == 1) {
        cout << "Micro Business Account\n";
    } if (choice == 2) {
        cout << "Small Business Account\n";
    } if (choice == 3) {
        cout << "Medium Business Account\n";
    } if (choice == 4) {
        cout << "Large Business Account\n";
    } if (choice == 5) {
        cout << "Merchant Account\n";
    } if (choice == 6) {
        cout << "Corporate Account\n";
    } if (choice == 7) {
        cout << "Master merchant Account\n";
    } if (choice == 8) {
        cout << "Marcopolo Account\n";
    } if (choice == 9) {
        cout << "Globalist Account\n";
    } if (choice == 10) {
        cout << "Exiting the program. Goodbye!\n";
        exit(0);
    }
}


// Function to show accounts
void showAccounts() {
    cout << "Accounts\n";
    cout << "1. Personal Accounts.\n";
    cout << "2. Business Accounts.\n";
    cout << "3. Quit.\n";
    cout << "Please select an account type: ";
    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (cin.fail() || choice < 1 || choice > 3) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cerr << "Invalid input. \n";
        cout << "1. Personal Accounts.\n";
        cout << "2. Business Accounts.\n";
        cout << "3. Quit.\n";
        cout << "Please select an account type: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    } if (choice == 1) {
        personalAccounts();
    } if (choice == 2) {
        businessAccounts();
    } else {
        exit(0);
    }
}
// Function to delete a client from the database
void deleteClientDetails() {
     cout << "Enter user ID number to delete details: ";
            string identity;
            getline(cin, identity);

            ifstream inFile("users.txt");
            if (!inFile.good()) {
                cerr << "Error opening file." << "\n";
                return;
            }

            ofstream tempFile("temp.txt");
            if (!tempFile.good()) {
                cerr << "Error opening temporary file.\n";
                inFile.close();
                return;
            }

            string line;
            bool found = false;
            std::vector<std::string> record;

            auto flush_record = [&](bool write){
                if (write) {
                    for (const auto& l : record) tempFile << l << "\n";
                    tempFile << "-----------------------------------------\n";
                }
                record.clear();
            };

            while (getline(inFile, line)) {
                if (line == "-----------------------------------------") {
                    bool hasId = false;
                    for (const auto& l : record) {
                        if (l.find("ID Number: " + identity) != string::npos) {
                            hasId = true;
                            break;
                        }
                    }
                    if (hasId) {
                        found = true; // do not write this record (delete it)
                        flush_record(false);
                    } else {
                        flush_record(true);
                    }
                } else {
                    record.push_back(line);
                }
            }

            // Handle last record if file doesn't end with separator
            if (!record.empty()) {
                bool hasId = false;
                for (const auto& l : record) {
                    if (l.find("ID Number: " + identity) != string::npos) {
                        hasId = true;
                        break;
                    }
                }
                if (hasId) {
                    found = true; // drop it
                    flush_record(false);
                } else {
                    flush_record(true);
                }
            }

            inFile.close();
            tempFile.close();

            if (found) {
                remove("users.txt");
                rename("temp.txt", "users.txt");
                cout << "User details deleted successfully.\n";
            } else {
                remove("temp.txt");
                cerr << "User not found.\n";
            }
        }

// Function for adding color to text
void addColor(string text, string color) {
    cout << "\x1B[" << color << "m" << text << "\x1B[0m\n";
    cout << "\n";
}
// Main function
int main() {
    cout << "Welcome to the Manzini City Bank\n";
    cout << "How can we assist you today?\n";
    createClientDatabaseFile();
    
    while (true) {
        cout << "1. Accounts\n";
        cout << "2. Investments\n";
        cout << "3. Credit\n";
        cout << "4. View Client Details\n";
        cout << "5. Update Client Details\n";
        cout << "6. Delete Client Details\n";
        cout << "7. Quit\n";
        cout << "Please select an option: ";
        int choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        while (cin.fail() || choice < 1 || choice > 7) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cerr << "Invalid input.\n";
            cout << "1. Accounts\n";
            cout << "2. Investments\n";
            cout << "3. Credit\n";
            cout << "4. View Client Details\n";
            cout << "5. Update Client Details\n";
            cout << "6. Delete Client Details\n";
            cout << "7. Quit\n";
            cout << "Please select an option: ";
            cin >> choice;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
        if (choice == 1) {
            showAccounts();
        } if (choice == 2) {
            investments();
        } if (choice == 3) {
            credit();
        } if (choice == 4) {
            viewClientDetails();
        } if (choice == 5) {
            updateClientDetails();
        } if (choice == 6) {
            deleteClientDetails();
        } if (choice == 7) {
            cout << "Exiting the program. Goodbye!" << endl;
            exit(0);
        }
    }
    return 0;
}



