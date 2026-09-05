#include <cstdio>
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
using std::cin;
using std::getline;
using std::cerr;

class Client{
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
    string spouseFirstName;
    string spouseLastName;
    string spousePhoneNumber;
    string occupation;
    string nationality;
    string houseNumber;
    string streetName;
    string town;
    string city;
    string postalCode;
    string province;
    string cardNumber;
    string accountNumber;
    string cvvNumber;
    string pinNumber;
};
// Prototype of functions
void createClientDatabaseFile();
void allocateCard(Client& client);
void saveClientDetails(const Client& client);
//void viewClientDetails(Client& client);
void collectClientDetails();
void openSavingsAccount();
void openSaveLiteAccount();
void openStudentAccount();
void studentAccount();
void savingsAccount();
void saveLiteAccount();
void personalAccounts();
//void businessAccounts(Client& client);
//void showAccounts();
//void searchDatabase();
void updateClientDetails();
void allocateCard();
//void deleteClientDetails(Client& client);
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
    if (cin.fail() ||age < 0 || age > 150) {
        return false;
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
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
bool isValidCardNumber(const string& cardNumber) {
    if (cardNumber.length() != 16 || cardNumber.find_first_not_of("0123456789") != string::npos) {
        return false;
    }
    return true;
}
bool isValidAccountNumber(const string& accountNumber) {
    if (accountNumber.length() != 10 || accountNumber.find_first_not_of("0123456789") != string::npos) {
        return false;
    }
    return true;
}
bool isValidCVVNumber(const string& cvvNumber) {
    if (cvvNumber.length() != 3 || cvvNumber.find_first_not_of("0123456789") != string::npos) {
        return false;
    }
    return true;
}
bool isValidPinNumber(const string& pinNumber) {
    if (pinNumber.length() != 4 || pinNumber.find_first_not_of("0123456789") != string::npos) {
        return false;
    }
    return true;
}
// Function to allocate a card to the client
void allocateCard(Client& client) {
    cout << "Creating a card for the client...\n";
    // The client is allocated a unique 16 digit card number, a 10 digit account number and three digit CVV number. The client is also allocated a 5 digit pin number. The card is then printed to the console and saved to the database.
    string cardNumber = "1234567890123456";
    string accountNumber = "1234567890";
    string cvvNumber = "123";
    string pinNumber = "1234";
    client.cardNumber = cardNumber;
    client.accountNumber = accountNumber;
    client.cvvNumber = cvvNumber;
    client.pinNumber = pinNumber;
    cout << "Card Number: " << cardNumber << "\n";
    cout << "Account Number: " << accountNumber << "\n";
    cout << "CVV Number: " << cvvNumber << "\n";
    cout << "Pin Number: " << pinNumber << "\n";
    cout << "Card created successfully.\n";
    cout << "-----------------------------------------\n";
    // The card is saved to the database
    ofstream cardFile("cards.txt", ios::app);
    if (!cardFile.is_open()) {
        cerr << "Error opening card file.\n";
        return;
    }
    cardFile << "Card Number: " << cardNumber << "\n";
    cardFile << "Account Number: " << accountNumber << "\n";
    cardFile << "CVV Number: " << cvvNumber << "\n";
    cardFile << "Pin Number: " << pinNumber << "\n";
    cardFile.close();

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
    if (client.maritalStatus == "Married") {
        userFile << "Spouse First Name: " << client.spouseFirstName << "\n";
        userFile << "Spouse Last Name: " << client.spouseLastName << "\n";
        userFile << "Spouse Phone Number: " << client.spousePhoneNumber << "\n";
    }
    userFile << "Occupation: " << client.occupation << "\n";
    userFile << "Nationality: " << client.nationality << "\n";
    userFile << "House Number: " << client.houseNumber << "\n";
    userFile << "Street Name: " << client.streetName << "\n";
    userFile << "Town: " << client.town << "\n";
    userFile << "City: " << client.city << "\n";
    userFile << "Postal Code: " << client.postalCode << "\n";
    userFile << "Province: " << client.province << "\n";
    userFile << "Card Number: " << client.cardNumber << "\n";
    userFile << "Account Number: " << client.accountNumber << "\n";
    userFile << "CVV Number: " << client.cvvNumber << "\n";
    userFile << "Pin Number: " << client.pinNumber << "\n";
    userFile << "-----------------------------------------\n";
    userFile.close();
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
// Function to update client details in the database
void updateClientDetails() {
    cout << "Updating client details...\n";
    cout << "Enter the ID number of the client to update: ";
    string idNumber;
    getline(cin, idNumber);
    if (!isValidIdNumber(idNumber)) {
        cout << "Invalid ID number. Please enter a valid ID number.\n";
        return;
    }
    ifstream userFile("users.txt");
    if (!userFile.is_open()) {
        cerr << "Error opening user file.\n";
        return;
    }
    ofstream tempFile("temp.txt");
    if (!tempFile.is_open()) {
        cerr << "Error opening temporary file.\n";
        userFile.close();
        return;
    }
    string line;
    bool found = false;
    bool skipRecord = false;

    while (getline(userFile, line)) {
        if (line.find("ID Number: " + idNumber) != string::npos) {
            found = true;
            skipRecord = true;
            cout << "Client found. Enter new details:\n";
            Client client;
            client.idNumber = idNumber;
            cout << "Title: ";
            getline(cin, client.title);
            client.title = capitaliseFirstLetter(client.title);
            while (!isValidTitle(client.title)) {
                cout << "Invalid title. Please enter a valid title (Mr, Ms, Miss, Mrs, Dr, Prof)\n";
                cout << "Title: ";
                getline(cin, client.title);
                client.title = capitaliseFirstLetter(client.title);
            }
            cout << "First Name: ";
            getline(cin, client.firstName);
            client.firstName = capitaliseFirstLetter(client.firstName);
            while (!isValidString(client.firstName)) {
                cout << "Invalid name. Please enter a valid name.\n";
                cout << "First Name: ";
                getline(cin, client.firstName);
                client.firstName = capitaliseFirstLetter(client.firstName);
            }
            cout << "Middle Name: ";
            getline(cin, client.middleName);
            client.middleName = capitaliseFirstLetter(client.middleName);
            while (!isValidString(client.middleName)) {
                if (client.middleName.empty()) {
                    break;
                }
                cout << "Invalid name. Please enter a valid name.\n";
                cout << "Middle Name: ";
                getline(cin, client.middleName);
                client.middleName = capitaliseFirstLetter(client.middleName);
            }
            cout << "Last Name: ";
            getline(cin, client.lastName);
            client.lastName = capitaliseFirstLetter(client.lastName);
            while (!isValidString(client.lastName)) {
                cout << "Invalid name. Please enter a valid name.\n";
                cout << "Last Name: ";
                getline(cin, client.lastName);
                client.lastName = capitaliseFirstLetter(client.lastName);
            }
            cout << "Gender: ";
            getline(cin, client.gender);
            client.gender = capitaliseFirstLetter(client.gender);
            while (!isValidGender(client.gender)) {
                cout << "Invalid gender. Please enter a valid gender (Male, Female, Other).\n";
                cout << "Gender: ";
                getline(cin, client.gender);
                client.gender = capitaliseFirstLetter(client.gender);
            }
            cout << "Age: ";
            cin >> client.age;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            while (!isValidAge(client.age)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "Invalid age. Please enter a valid age.\n";
                cout << "Age: ";
                cin >> client.age;
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
            cout << "Date of Birth: ";
            getline(cin, client.dateOfBirth);
            while (!isValidDateOfBirth(client.dateOfBirth)) {
                cout << "Invalid date of birth. Please enter a valid date of birth in the format dd/mm/yyyy.\n";
                cout << "Date of Birth: ";
                getline(cin, client.dateOfBirth);
            }
            cout << "Phone Number: ";
            getline(cin, client.phoneNumber);
            while (!isValidPhoneNumber(client.phoneNumber)) {
                if (client.phoneNumber.empty()) {
                    break;
                }
                cout << "Invalid phone number. Please enter a valid phone number.\n";
                cout << "Phone Number: ";
                getline(cin, client.phoneNumber);
            }
            cout << "Email Address: ";
            getline(cin, client.emailAddress);
            while (!isValidEmailAddress(client.emailAddress)) {
                if (client.emailAddress.empty()) {
                    break;
                }
                cout << "Invalid email address. Please enter a valid email address.\n";
                cout << "Email Address: ";
                getline(cin, client.emailAddress);
            }
            cout << "Marital Status: ";
            getline(cin, client.maritalStatus);
            client.maritalStatus = capitaliseFirstLetter(client.maritalStatus);
            while (!isValidMaritalStatus(client.maritalStatus)) {
                cout << "Invalid marital status. Please enter a valid marital status (Single, Married, Divorced, Widowed, Separated).\n";
                cout << "Marital Status: ";
                getline(cin, client.maritalStatus);
                client.maritalStatus = capitaliseFirstLetter(client.maritalStatus);
            }
            if (client.maritalStatus == "Married") {
                cout << "Spouse First Name: ";
                getline(cin, client.spouseFirstName);
                client.spouseFirstName = capitaliseFirstLetter(client.spouseFirstName);
                while (!isValidString(client.spouseFirstName)) {
                    cout << "Invalid spouse first name. Please enter a valid spouse first name.\n";
                    cout << "Spouse First Name: ";
                    getline(cin, client.spouseFirstName);
                    client.spouseFirstName = capitaliseFirstLetter(client.spouseFirstName);
                }
                cout << "Spouse Last Name: ";
                getline(cin, client.spouseLastName);
                client.spouseLastName = capitaliseFirstLetter(client.spouseLastName);
                while (!isValidString(client.spouseLastName)) {
                    cout << "Invalid spouse last name. Please enter a valid spouse last name.\n";
                    cout << "Spouse Last Name: ";
                    getline(cin, client.spouseLastName);
                    client.spouseLastName = capitaliseFirstLetter(client.spouseLastName);
                }
                cout << "Spouse Phone Number: ";
                getline(cin, client.spousePhoneNumber);
                while (!isValidPhoneNumber(client.spousePhoneNumber)) {
                    cout << "Invalid spouse phone number. Please enter a valid spouse phone number.\n";
                    cout << "Spouse Phone Number: ";
                    getline(cin, client.spousePhoneNumber);
                }
            }
            cout << "Occupation: ";
            getline(cin, client.occupation);
            client.occupation = capitaliseFirstLetter(client.occupation);
            while (!isValidString(client.occupation)) {
                cout << "Invalid occupation. Please enter a valid occupation.\n";
                cout << "Occupation: ";
                getline(cin, client.occupation);
                client.occupation = capitaliseFirstLetter(client.occupation);
            }
            cout << "Nationality: ";
            getline(cin, client.nationality);
            client.nationality = capitaliseFirstLetter(client.nationality);
            while (!isValidString(client.nationality)) {
                cout << "Invalid nationality. Please enter a valid nationality.\n";
                cout << "Nationality: ";
                getline(cin, client.nationality);
                client.nationality = capitaliseFirstLetter(client.nationality);
            }
            cout << "House Number: ";
            getline(cin, client.houseNumber);
            while (client.houseNumber.empty()) {
                cout << "Invalid house number. Please enter a valid house number.\n";
                cout << "House Number: ";
                getline(cin, client.houseNumber);
            }
            cout << "Street Name: ";
            getline(cin, client.streetName);
            client.streetName = capitaliseFirstLetter(client.streetName);
            while (client.streetName.empty()) {
                cout << "Invalid street name. Please enter a valid street name.\n";
                cout << "Street Name: ";
                getline(cin, client.streetName);
                client.streetName = capitaliseFirstLetter(client.streetName);
            }
            cout << "Town: ";
            getline(cin, client.town);
            client.town = capitaliseFirstLetter(client.town);
            while (!isValidString(client.town)) {
                cout << "Invalid town. Please enter a valid town.\n";
                cout << "Town: ";
                getline(cin, client.town);
                client.town = capitaliseFirstLetter(client.town);
            }
            cout << "City: ";
            getline(cin, client.city);
            client.city = capitaliseFirstLetter(client.city);
            while (!isValidString(client.city)) {
                cout << "Invalid city. Please enter a valid city.\n";
                cout << "City: ";
                getline(cin, client.city);
                client.city = capitaliseFirstLetter(client.city);
            }
            cout << "Postal Code: ";
            getline(cin, client.postalCode);
            while (!isValidPostalCode(client.postalCode)) {
                cout << "Invalid postal code. Please enter a valid postal code.\n";
                cout << "Postal Code: ";
                getline(cin, client.postalCode);
            }
            cout << "Province: ";
            getline(cin, client.province);
            client.province = capitaliseFirstLetter(client.province);
            while (!isValidProvince(client.province)) {
                cout << "Invalid province. Please enter a valid province.\n";
                cout << "Province: ";
                getline(cin, client.province);
                client.province = capitaliseFirstLetter(client.province);
            }
            cout << "Card Number: ";
            getline(cin, client.cardNumber);
            while (!isValidCardNumber(client.cardNumber)) {
                cout << "Invalid card number. Please enter a valid card number.\n";
                cout << "Card Number: ";
                getline(cin, client.cardNumber);
            }
            cout << "Account Number: ";
            getline(cin, client.accountNumber);
            while (!isValidAccountNumber(client.accountNumber)) {
                cout << "Invalid account number. Please enter a valid account number.\n";
                cout << "Account Number: ";
                getline(cin, client.accountNumber);
            }
            cout << "CVV Number: ";
            getline(cin, client.cvvNumber);
            while (!isValidCVVNumber(client.cvvNumber)) {
                cout << "Invalid CVV number. Please enter a valid CVV number.\n";
                cout << "CVV Number: ";
                getline(cin, client.cvvNumber);
            }
            cout << "Pin Number: ";
            getline(cin, client.pinNumber);
            while (!isValidPinNumber(client.pinNumber)) {
                cout << "Invalid pin number. Please enter a valid pin number.\n";
                cout << "Pin Number: ";
                getline(cin, client.pinNumber);
            }

            tempFile << "Title: " << client.title << "\n";
            tempFile << "First Name: " << client.firstName << "\n";
            tempFile << "Middle Name: " << client.middleName << "\n";
            tempFile << "Last Name: " << client.lastName << "\n";
            tempFile << "Gender: " << client.gender << "\n";
            tempFile << "Age: " << client.age << "\n";
            tempFile << "Date of Birth: " << client.dateOfBirth << "\n";
            tempFile << "ID Number: " << client.idNumber << "\n";
            tempFile << "Phone Number: " << client.phoneNumber << "\n";
            tempFile << "Email Address: " << client.emailAddress << "\n";
            tempFile << "Marital Status: " << client.maritalStatus << "\n";
            if (client.maritalStatus == "Married") {
                tempFile << "Spouse First Name: " << client.spouseFirstName << "\n";
                tempFile << "Spouse Last Name: " << client.spouseLastName << "\n";
                tempFile << "Spouse Phone Number: " << client.spousePhoneNumber << "\n";
            }
            tempFile << "Occupation: " << client.occupation << "\n";
            tempFile << "Nationality: " << client.nationality << "\n";
            tempFile << "House Number: " << client.houseNumber << "\n";
            tempFile << "Street Name: " << client.streetName << "\n";
            tempFile << "Town: " << client.town << "\n";
            tempFile << "City: " << client.city << "\n";
            tempFile << "Postal Code: " << client.postalCode << "\n";
            tempFile << "Province: " << client.province << "\n";
            tempFile << "Card Number: " << client.cardNumber << "\n";
            tempFile << "Account Number: " << client.accountNumber << "\n";
            tempFile << "CVV Number: " << client.cvvNumber << "\n";
            tempFile << "Pin Number: " << client.pinNumber << "\n";
            tempFile << "-----------------------------------------\n";
            cout << "Client details saved successfully.\n";
            continue;
        }

        if (skipRecord) {
            if (line == "-----------------------------------------") {
                tempFile << line << "\n";
                skipRecord = false;
            }
            continue;
        }

        tempFile << line << "\n";
    }

    userFile.close();
    tempFile.close();

    if (!found) {
        remove("temp.txt");
        cout << "No client found with that ID number.\n";
        return;
    }

    remove("users.txt");
    rename("temp.txt", "users.txt");
    cout << "Client details updated successfully.\n";
}
// Function to collect client details
void collectClientDetails() {
    cout << "Title: ";
    string title;
    getline(cin, title);
    title = capitaliseFirstLetter(title);
    while (!isValidTitle(title)) {
        cout << "Invalid title. Please enter a valid title (Mr, Ms, Miss, Mrs, Dr, Prof)\n";
        cout << "Title: ";
        getline(cin, title);
        title = capitaliseFirstLetter(title);
    }
    cout << "First Name: ";
    string firstName;
    getline(cin, firstName);
    firstName = capitaliseFirstLetter(firstName);
    while (!isValidString(firstName)) {
        cout << "Invalid first name. Please enter a valid first name.\n";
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
            break; // Allow empty middle name
        }
        cout << "Invalid middle name. Please enter a valid middle name.\n";
        cout << "Middle Name: ";
        getline(cin, middleName);
        middleName = capitaliseFirstLetter(middleName);
    }
    cout << "Last Name: ";
    string lastName;
    getline(cin, lastName);
    lastName = capitaliseFirstLetter(lastName);
    while (!isValidString(lastName)) {
        cout << "Invalid last name. Please enter a valid last name.\n";
        cout << "Last Name: ";
        getline(cin, lastName);
        lastName = capitaliseFirstLetter(lastName);
    }
    cout << "Gender: ";
    string gender;
    getline(cin, gender);
    gender = capitaliseFirstLetter(gender);
    while (!isValidGender(gender)) {
        cout << "Invalid gender. Please enter a valid gender (Male, Female, Other).\n";
        cout << "Gender: ";
        getline(cin, gender);
        gender = capitaliseFirstLetter(gender);
    }
    cout << "Age: ";
    int age;
    cin >> age;
    cin.ignore(std::numeric_limits<streamsize>::max(), '\n');
    while (!isValidAge(age)) {
        cin.clear();
        cin.ignore(std::numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid age. Please enter a valid age.\n";
        cout << "Age: ";
        cin >> age;
        cin.ignore(std::numeric_limits<streamsize>::max(), '\n');
    }
    cout << "Date of Birth: ";
    string dateOfBirth;
    getline(cin, dateOfBirth);
    while (!isValidDateOfBirth(dateOfBirth)) {
        cout << "Invalid date of birth. Please enter a valid date of birth in the format dd/mm/yyyy.\n";
        cout << "Date of Birth: ";
        getline(cin, dateOfBirth);
    }
    cout << "ID Number: ";
    string idNumber;
    getline(cin, idNumber);
    while (!isValidIdNumber(idNumber)) {
        cout << "Invalid ID number. Please enter a valid ID number.\n";
        cout << "ID Number: ";
        getline(cin, idNumber);
    }
    cout << "Phone Number: ";
    string phoneNumber;
    getline(cin, phoneNumber);
    while (!isValidPhoneNumber(phoneNumber)) {
    if (phoneNumber.empty()){
	break; //Allow empty phone number
	}
        cout << "Invalid phone number. Please enter a valid phone number.\n";
        cout << "Phone Number: ";
        getline(cin, phoneNumber);
    }
    cout << "Email Address: ";
    string emailAddress;
    getline(cin, emailAddress);
    while (!isValidEmailAddress(emailAddress)) { 
    if (emailAddress.empty()){
        break; // Allow empty email address
        }
        cout << "Invalid email address. Please enter a valid email address.\n";
        cout << "Email Address: ";
        getline(cin, emailAddress);
    }
    string spouseFirstName;
    string spouseLastName;
    string spousePhoneNumber;
    cout << "Marital Status: ";
    string maritalStatus;
    getline(cin, maritalStatus);
    maritalStatus = capitaliseFirstLetter(maritalStatus);
    while (!isValidMaritalStatus(maritalStatus)) {
        cout << "Invalid marital status. Please enter a valid marital status (Single, Married, Divorced, Widowed).\n";
        cout << "Marital Status: ";
        getline(cin, maritalStatus);
        maritalStatus = capitaliseFirstLetter(maritalStatus);
    }
    if (maritalStatus == "Married") {
        cout << "Spouse First Name: ";
        string spouseFirstName;
        getline(cin, spouseFirstName);
        spouseFirstName = capitaliseFirstLetter(spouseFirstName);
        while (!isValidString(spouseFirstName)) {
            cout << "Invalid spouse first name. Please enter a valid spouse first name.\n";
            cout << "Spouse First Name: ";
            getline(cin, spouseFirstName);
            spouseFirstName = capitaliseFirstLetter(spouseFirstName);
        }
        cout << "Spouse Last Name: ";
        string spouseLastName;
        getline(cin, spouseLastName);
        spouseLastName = capitaliseFirstLetter(spouseLastName);
        while (!isValidString(spouseLastName)) {
            cout << "Invalid spouse last name. Please enter a valid spouse last name.\n";
            cout << "Spouse Last Name: ";
            getline(cin, spouseLastName);
            spouseLastName = capitaliseFirstLetter(spouseLastName);
        }
        cout << "Spouse Phone Number: ";
        string spousePhoneNumber;
        getline(cin, spousePhoneNumber);
        spousePhoneNumber = capitaliseFirstLetter(spousePhoneNumber);
        while (!isValidPhoneNumber(spousePhoneNumber)) {
            cout << "Invalid spouse phone number. Please enter a valid spouse phone number.\n";
            cout << "Spouse Phone Number: ";
            getline(cin, spousePhoneNumber);
            spousePhoneNumber = capitaliseFirstLetter(spousePhoneNumber);
        }
    }
    cout << "Occupation: ";
    string occupation;
    getline(cin, occupation);
    occupation = capitaliseFirstLetter(occupation);
    while (!isValidString(occupation)) {
        cout << "Invalid occupation. Please enter a valid occupation.\n";
        cout << "Occupation: ";
        getline(cin, occupation);
        occupation = capitaliseFirstLetter(occupation);
    }
    cout << "Nationality: ";
    string nationality;
    getline(cin, nationality);
    nationality = capitaliseFirstLetter(nationality);
    while (!isValidString(nationality)) {
        cout << "Invalid nationality. Please enter a valid nationality.\n";
        cout << "Nationality: ";
        getline(cin, nationality);
        nationality = capitaliseFirstLetter(nationality);
    }
    cout << "House Number: ";
    string houseNumber;
    getline(cin, houseNumber);
    houseNumber = capitaliseFirstLetter(houseNumber);
    while (houseNumber.empty()) {
        cout << "Invalid house number. Please enter a valid house number.\n";
        cout << "House Number: ";
        getline(cin, houseNumber);
        houseNumber = capitaliseFirstLetter(houseNumber);
    }
    cout << "Street Name: ";
    string streetName;
    getline(cin, streetName);
    streetName = capitaliseFirstLetter(streetName);
    while (streetName.empty()) {
        cout << "Invalid street name. Please enter a valid street name.\n";
        cout << "Street Name: ";
        getline(cin, streetName);
        streetName = capitaliseFirstLetter(streetName);
    }
    cout << "Town: ";
    string town;
    getline(cin, town);
    town = capitaliseFirstLetter(town);
    while (!isValidString(town)) {
        cerr << "Invalid town. Please enter a valid town.\n";
        cout << "Town: ";
        getline(cin, town);
        town = capitaliseFirstLetter(town);
    }
    cout << "City: ";
    string city;
    getline(cin, city);
    city = capitaliseFirstLetter(city);
    while (!isValidString(city)) {
        cout << "Invalid city. Please enter a valid city.\n";
        cout << "City: ";
        getline(cin, city);
        city = capitaliseFirstLetter(city);
    }
    cout << "Postal Code: ";
    string postalCode;
    getline(cin, postalCode);
    postalCode = capitaliseFirstLetter(postalCode);
    while (!isValidPostalCode(postalCode)) {
        cout << "Invalid postal code. Please enter a valid postal code.\n";
        cout << "Postal Code: ";
        getline(cin, postalCode);
        postalCode = capitaliseFirstLetter(postalCode);
    }
    cout << "Province: ";
    string province;
    getline(cin, province);
    province = capitaliseFirstLetter(province);
    while (!isValidProvince(province)) {
        cout << "Invalid province. Please enter a valid province.\n";
        cout << "Province: ";
        getline(cin, province);
        province = capitaliseFirstLetter(province);
    }
        Client client{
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
        spouseFirstName,
        spouseLastName,
        spousePhoneNumber,
        occupation,
        nationality,
        houseNumber,
        streetName,
        town,
        city,
        postalCode,
        province,
        "",
        "",
        "",
        ""
    };
    allocateCard(client);
    saveClientDetails(client);
    cout << "Client details saved successfully.\n";
}

// Function to open a savelite account
void openSaveLiteAccount() {
    cout << "SaveLite Account\n";
    collectClientDetails();
}
// Function to open a savings account
void openSavingsAccount() {
    cout << "Savings Account\n";
    collectClientDetails();
}
// Function to open a student account
void openStudentAccount() {
    cout << "Student Account\n";
    collectClientDetails();
}
// Function for student account
void studentAccount() {
    cout << "Student Account\n";
    cout << "-----------------------------------------\n";
    cout << "1. Deposit\n";
    cout << "2. Withdraw\n";
    cout << "3. Check Balance\n";
    cout << "4. Open Student Account\n";
    cout << "5. View Client Details\n";
    cout << "6. Update Client Details\n";
    cout << "7. Delete Client Details\n";
    cout << "8. Search Database\n";
    cout << "9. Show Accounts\n";
    cout << "0. Back\n";
    cout << "Please make a selection: ";
    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (cin.fail() || choice < 0 || choice > 9) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input.\n";
        cout << "1. Deposit\n";
        cout << "2. Withdraw\n";
        cout << "3. Check Balance\n";
        cout << "4. Open Student Account\n";
        cout << "5. View Client Details\n";
        cout << "6. Update Client Details\n";
        cout << "7. Delete Client Details\n";
        cout << "8. Search Database\n";
        cout << "9. Show Accounts\n";
        cout << "0. Back\n";
        cout << "Please make a selection: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    if (choice == 1) {
        //deposit();
    } else if (choice == 2) {
        //withdraw();
    } else if (choice == 3) {
        //checkBalance();
    } else if (choice == 4) {
        openStudentAccount();
    } else if (choice == 5) {
        //viewClientDetails();
    } else if (choice == 6) {
        updateClientDetails();
    } else if (choice == 7) {
        //deleteClientDetails();
    } else if (choice == 8) {
        //searchDatabase();
    } else if (choice == 9) {
        //showAccounts();
    } else if (choice == 0) {
        return;
    }
}
// Function for SaveLite Account
void saveLiteAccount() {
    cout << "SaveLite Account\n";
    cout << "-----------------------------------------\n";
    cout << "1. Deposit\n";
    cout << "2. Withdraw\n";
    cout << "3. Check Balance\n";
    cout << "4. Open SaveLite Account\n";
    cout << "5. View Client Details\n";
    cout << "6. Update Client Details\n";
    cout << "7. Delete Client Details\n";
    cout << "8. Search Database\n";
    cout << "9. Show Accounts\n";
    cout << "0. Back\n";
    cout << "Please make a selection: ";
    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (cin.fail() || choice < 0 || choice > 9) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input.\n";
        cout << "1. Deposit\n";
        cout << "2. Withdraw\n";
        cout << "3. Check Balance\n";
        cout << "4. Open SaveLite Account\n";
        cout << "5. View Client Details\n";
        cout << "6. Update Client Details\n";
        cout << "7. Delete Client Details\n";
        cout << "8. Search Database\n";
        cout << "9. Show Accounts\n";
        cout << "0. Back\n";
        cout << "Please make a selection: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    if (choice == 1) {
        
        //deposit(client);
    } else if (choice == 2) {
        //withdraw(client);
    } else if (choice == 3) {
        //checkBalance(client);
    } else if (choice == 4) {
        openSaveLiteAccount();
    } else if (choice == 5) {
        //viewClientDetails(client);
    } else if (choice == 6) {
        updateClientDetails();
    } else if (choice == 7) {
        //deleteClientDetails(client);
    } else if (choice == 8) {
        //searchDatabase(client);
    } else if (choice == 9) {
        //showAccounts(client);
    } else if (choice == 0) {
        return;
    }
}
// Function for Savings Account
void savingsAccount() {
    cout << "Savings Account\n";
    cout << "-----------------------------------------\n";
    cout << "1. Deposit\n";
    cout << "2. Withdraw\n";
    cout << "3. Check Balance\n";
    cout << "4. Open Savings Account\n";
    cout << "5. View Client Details\n";
    cout << "6. Update Client Details\n";
    cout << "7. Delete Client Details\n";
    cout << "8. Search Database\n";
    cout << "9. Show Accounts\n";
    cout << "0. Back\n";
    cout << "Please make a selection: ";
    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (cin.fail() || choice < 0 || choice > 9) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input.\n";
        cout << "1. Deposit\n";
        cout << "2. Withdraw\n";
        cout << "3. Check Balance\n";
        cout << "4. Open Savings Account\n";
        cout << "5. View Client Details\n";
        cout << "6. Update Client Details\n";
        cout << "7. Delete Client Details\n";
        cout << "8. Search Database\n";
        cout << "9. Show Accounts\n";
        cout << "0. Back\n";
        cout << "Please make a selection: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    if (choice == 1) {
        //deposit(client);
    } else if (choice == 2) {
        //withdraw(client);
    } else if (choice == 3) {
        //checkBalance(client);
    } else if (choice == 4) {
        openSavingsAccount();
    } else if (choice == 5) {
        //viewClientDetails(client);
    } else if (choice == 6) {
        updateClientDetails();
    } else if (choice == 7) {
        //deleteClientDetails(client);
    } else if (choice == 8) {
        //searchDatabase(client);
    } else if (choice == 9) {
        //showAccounts(client);
    } else if (choice == 0) {
        return;
    }
}
// Function for personal accounts
void personalAccounts() {
    cout << "1. Savings Account\n";
    cout << "2. SaveLite Account\n";
    cout << "3. Student Account\n";
    cout << "0. Back\n";
    cout << "Please make a selection: ";
    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (cin.fail() || choice < 0 || choice > 3) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input.\n";
        cout << "1. Savings Account\n";
        cout << "2. SaveLite Account\n";
        cout << "3. Student Account\n";
        cout << "0. Back\n";
        cout << "Please make a selection: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    if (choice == 1) {
        savingsAccount();
    } else if (choice == 2) {
        saveLiteAccount();
    } else if (choice == 3) {
        studentAccount();
    } else if (choice == 0) {
        return;
    }
}
//Main function
int main() {
    cout << "Welcome to Manzini City Bank\n";
    while (true) {
    createClientDatabaseFile();    
    cout << "1. Personal Accounts\n";
    cout << "2. Business Accounts\n";
    cout << "3. Personal Loans\n";
    cout << "4. Business Loans\n";
    cout << "5. Investments\n";
    cout << "0. Exit\n";
    cout << "Please make a selection: ";
    int choice;
    cin >> choice;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    while (cin.fail() || choice < 0 || choice > 5) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input.\n";
        cout << "1. Personal Accounts\n";
        cout << "2. Business Accounts\n";
        cout << "3. Personal Loans\n";
        cout << "4. Business Loans\n";
        cout << "5. Investments\n";
        cout << "0. Exit\n";
        cout << "Please make a selection: ";
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
    if (choice == 1) {
        personalAccounts();
    } else if (choice == 2) {
        //businessAccounts(client);
    } else if (choice == 3) {
        //personalLoans(client);
    } else if (choice == 4) {
        //businessLoans(client);
    } else if (choice == 5) {
        //investments(client);
    } else if (choice == 0) {
        cout << "Closing the program. Goodbye!\n";
        exit(0);
    }
    
    }
    return 0;
}
