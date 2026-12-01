#include <cstdio>
#include <iostream>
#include <fstream>
#include <ios>
#include <vector>
#include <string>
#include <limits>
#include <random>


class Client{
public:
    std::string title;
    std::string firstName;
    std::string middleName;
    std::string lastName;
    std::string gender;
    int age;
    std::string dateOfBirth;
    std::string idNumber;
    std::string phoneNumber;
    std::string emailAddress;
    std::string maritalStatus;
    std::string spouseFirstName;
    std::string spouseLastName;
    std::string spousePhoneNumber;
    std::string occupation;
    std::string nationality;
    std::string houseNumber;
    std::string streetName;
    std::string town;
    std::string city;
    std::string postalCode;
    std::string province;
    std::string cardNumber;
    std::string accountNumber;
    std::string cvvNumber;
    std::string pinNumber;
};
// Prototype of functions
void createClientDatabaseFile();
void createTransactionDatabaseFile();
void allocateCard(Client& client);
void saveClientDetails(const Client& client);
void viewClientDetails(Client& client);
void viewClientDetailsWithAccountNumber(Client& client);
void deleteClientDetailsWithIdNumber(Client& client);
void deleteClientDetailsWithAccountNumber(Client& client);
void viewTransactionHistory(const Client& client, const std::string& transactionType, double amount);
void collectClientDetails(Client &client);
void openSavingsAccount();
void openSaveLiteAccount();
void openStudentAccount();
void studentAccount();
void savingsAccount();
void saveLiteAccount();
std::string generateRandomCardNumber();
std::string generateRandomAccountNumber();
std::string generateRandomCvvNumber();
void personalAccounts();
void depositMoney(const Client& client, double amount);
void saveTransaction(const Client& client, const std::string& transactionType, double amount);
//void businessAccounts(Client& client);
//void showAccounts();
void updateClientDetails();
void allocateCard();
// The first letter of a std::string is capitalised
std::string capitaliseFirstLetter(const std::string& input) {
    if (input.empty()) {
        return input;
    }
    std::string result = input;
    result[0] = std::toupper(result[0]);
    for (size_t i = 1; i < result.length(); ++i) {
        result[i] = std::tolower(result[i]);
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
bool isValidTitle(const std::string& title) {
    return (title == "Mr" || title == "Ms" || title == "Miss" || title == "Mrs" || title == "Dr" || title == "Prof");
}
bool isValidString(const std::string& input) {
    for (unsigned char c : input) {
        if (!std::isalpha(c) && !std::isspace(c)) {
            return false;
        }
    }
    return true;
}
bool isValidGender(const std::string& gender) {
    return (gender == "Male" || gender == "Female" || gender == "Other");
}
bool isValidAge(int age) {
    if (std::cin.fail() || age < 0 || age > 150) {
        return false;
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    return true;
}
bool isValidDateOfBirth(const std::string& dateOfBirth) {
    if (dateOfBirth.length() != 10 || dateOfBirth[2] != '/' || dateOfBirth[5] != '/' || dateOfBirth.find_first_not_of("0123456789/") != std::string::npos) {
        return false;
    }
    return true;
}
bool isValidAccountNumber(const std::string accountNumber) {
    if (accountNumber.length() != 10 || accountNumber.find_first_not_of("0123456789") != std::string::npos) {
        return false;
    }
    return true;
}
bool isValidIdNumber(const std::string& idNumber) {
    if (idNumber.length() != 13 || idNumber.find_first_not_of("0123456789") != std::string::npos) {
        return false;
    }
    return true;
}
bool isValidMaritalStatus(const std::string& maritalStatus) {
    return (maritalStatus == "Single" || maritalStatus == "Married" || maritalStatus == "Divorced" || maritalStatus == "Widowed" || maritalStatus == "Separated");
}
bool isValidPhoneNumber(const std::string& phoneNumber) {
    if (phoneNumber.length() != 10 || phoneNumber[0] != '0' || phoneNumber.find_first_not_of("0123456789") != std::string::npos) {
        return false;
    }
    return true;
}
bool isValidEmailAddress(const std::string& emailAddress) {
    if (emailAddress.find('@') == std::string::npos || emailAddress.find('.') == std::string::npos) {
        return false;
    }
    return true;
}
bool isValidProvince(const std::string& province) {
    return (province == "Eastern cape" || province == "Free state" || province == "Gauteng" || province == "Mpumalanga" || province == "Kwazulu-natal" || province == "Northern cape" || province == "North west" || province == "Western cape" || province == "Limpopo");
}
bool isValidPostalCode(const std::string& postalCode) {
    if (postalCode.length() != 4 || postalCode.find_first_not_of("0123456789") != std::string::npos) {
        return false;
    }
    return true;
}
bool isValidPinNumber(const std::string& pinNumber) {
    if (pinNumber.length() != 4 || pinNumber.find_first_not_of("0123456789") != std::string::npos) {
        return false;
    }
    return true;
}
// Function to generate a random 16 digit card number 
std::string generateRandomCardNumber() {
    static std::random_device randomDevice;
    static std::mt19937 generator(randomDevice());

    std::uniform_int_distribution<int> firstDigitDistribution(1, 9);
    std::uniform_int_distribution<int> digitDistribution(0, 9);

    std::string cardNumber;
    cardNumber.reserve(16);
    cardNumber += static_cast<char>('0' + firstDigitDistribution(generator));
    for (int i = 1; i < 16; ++i) {
        cardNumber += static_cast<char>('0' + digitDistribution(generator));
    }
    return cardNumber;
}
//Function to generate a random 10 digit account number
std::string generateRandomAccountNumber() {
    static std::random_device randomDevice;
    static std::mt19937 generator(randomDevice());

    std::uniform_int_distribution<int> firstDigitDistribution(1, 9);
    std::uniform_int_distribution<int> digitDistribution(0, 9);

    std::string accountNumber;
    accountNumber.reserve(10);
    accountNumber += static_cast<char>('0' + firstDigitDistribution(generator));
    for (int i = 1; i < 10; ++i) {
        accountNumber += static_cast<char>('0' + digitDistribution(generator));
    }
    return accountNumber;
} 
// Function to generate a random 3 digit cvv number
std::string generateRandomCvvNumber() {
    static std::random_device randomDevice;
    static std::mt19937 generator(randomDevice());

    std::uniform_int_distribution<int> firstDigitDistribution(1, 9);
    std::uniform_int_distribution<int> digitDistribution(0, 9);

    std::string cvvNumber;
    cvvNumber.reserve(3);
    cvvNumber += static_cast<char>('0' + firstDigitDistribution(generator));
    for (int i = 1; i < 3; ++i) {
        cvvNumber += static_cast<char>('0' + digitDistribution(generator));
    }
    return cvvNumber;
}
// Function to delete a client's details with account number
void deleteClientWithAccountNumber(Client &client, const std::string& accountNumber) {
    std::ifstream inFile ("users.txt");
    std::cout << "Checking for client's details...\n";
    if (!inFile.good()) {
        std::cerr << "Error opening file...\n";
        return;
    }
    // Read the file and store records
    std::vector<std::vector<std::string>> records;
    std::vector<std::string> currentRecord;
    std::string line;
    while (std::getline(inFile, line)) {
        currentRecord.emplace_back(line);
        if (line == "----------------------------------------") {
            records.emplace_back(currentRecord);
            currentRecord.clear();
        }
    }
    if (!currentRecord.empty()) {
        records.emplace_back(currentRecord);
    }
    inFile.close();

    bool found = false;
    for (const auto& rec : records) {
        for (const auto& l : rec) {
            if (!accountNumber.empty() && (l == "Account Number: " + accountNumber || l.find("Account Number: " + accountNumber) != std::string::npos)) {
                found = true;
                break;
            }
        }
        if (found) {
            break;
        }
    }

    if (found) {
        std::ofstream outFile ("users.txt");
        if (!outFile.good()) {
            std::cerr << "Error opening file for writing.\n";
            return;
        }
        for (const auto& rec : records) {
            bool match = false;
            for (const auto& l : rec) {
                if (!accountNumber.empty() && (l == "Account Number: " + accountNumber || l.find("Account Number: " + accountNumber) != std::string::npos)) {
                    match = true;
                    break;
                }
            }
            if (!match) {
                for (const auto& l : rec) {
                    outFile << l << "\n";
                }
            }
        }
        outFile.close();
        std::cout << "Client details deleted successfully.\n";
    } else {
        std::cerr << "Client not found.\n";
    }
    client.accountNumber = accountNumber;
}

// Function to delete a client's details with ID Number
void deleteClientDetailsWithIdNumber(Client &client) {
    std::string idNumber;
    std::string accountNumber;
    std::cout << "Preparing to delete a client's details.\n";
    std::cout << "Enter ID / Account Number of client.\n";
    std::cout << "ID or Account Number: ";
    std::getline(std::cin, idNumber);
    if (idNumber.length() == 10) {
        deleteClientWithAccountNumber(client, idNumber);
        return;
    }
    while (!isValidIdNumber(idNumber)) {
        std::cerr << "Invalid ID or Account Number. Please enter a valid 13 digit ID Number or a 10 digit account number.\n";
        std::cout << "Enter ID / Account Number of client.\n";
        std::getline(std::cin, idNumber);
    }
    std::ifstream inFile ("users.txt");
    std::cout << "Checking for client's details...\n";
    if (!inFile.good()) {
        std::cerr << RED << "Error opening file...\n";
        return;
    }
    // Read the file and store records
    std::vector<std::vector<std::string>> records;
    std::vector<std::string> currentRecord;
    std::string line;
    while (std::getline(inFile, line)) {
        currentRecord.emplace_back(line);
        if (line == "----------------------------------------") {
            records.emplace_back(currentRecord);
            currentRecord.clear();
        }
    }
    if (!currentRecord.empty()) {
        records.emplace_back(currentRecord);
    }
    inFile.close();

    bool found = false;
    for (const auto& rec : records) {
        for (const auto& l : rec) {
            if (!idNumber.empty() && (l == "ID Number: " + idNumber || l.find("ID Number: " + idNumber) != std::string::npos)) {
                found = true;
                break;
            }
        }
        if (found) {
            break;
        }
    }

    if (found) {
        std::ofstream outFile ("users.txt");
        if (!outFile.good()) {
            std::cerr << RED << "Error opening file for writing." << RESET << "\n";
            return;
        }
        for (const auto& rec : records) {
            bool match = false;
            for (const auto& l : rec) {
                if (!idNumber.empty() && (l == "ID Number: " + idNumber || l.find("ID Number: " + idNumber) != std::string::npos)) {
                    match = true;
                    break;
                }
            }
            if (!match) {
                for (const auto& l : rec) {
                    outFile << l << "\n";
                }
            }
        }
        outFile.close();
        std::cout << "Passenger details deleted successfully.\n";
    } else {
        std::cerr << "Passenger not found.\n";
    }
    client.idNumber = idNumber;
}
// Function to allocate a card to the client
void allocateCard(Client& client) {
    std::cout << "Creating a card for the client...\n";
    // The client is allocated a unique 16 digit card number, a 10 digit account number and three digit CVV number. The client is also allocated a 5 digit pin number. The card is then printed to the console and saved to the database.
    std::string firstName = client.firstName;
    std::string lastName = client.lastName;
    std::string idNumber = client.idNumber;
    std::string cardNumber = generateRandomCardNumber();
    std::string accountNumber = generateRandomAccountNumber();
    std::string cvvNumber = generateRandomCvvNumber();
    std::cout << "First Name: " << firstName << "\n";
    std::cout << "Last Name: " << lastName << "\n";
    std::cout << "ID Number: " << idNumber << "\n";
    std::cout << "Card Number: " << cardNumber << "\n";
    std::cout << "Account Number: " << accountNumber << "\n";
    std::cout << "CVV Number: " << cvvNumber << "\n";
    std::cout << "Card created successfully.\n";
    client.firstName = firstName;
    client.lastName = lastName;
    client.idNumber = idNumber;
    client.cardNumber = cardNumber;
    client.accountNumber = accountNumber;
    client.cvvNumber = cvvNumber;
    std::cout << "-----------------------------------------\n";
    // The card is saved to the database
    std::ofstream cardFile("cards.txt", std::ios::app);
    if (!cardFile.is_open()) {
        std::cerr << "Error opening card file.\n";
        return;
    }
    cardFile << "Client First Name: " << firstName << "\n";
    cardFile << "Client Last Name: " << lastName << "\n";
    cardFile << "Client ID Number: " << idNumber << "\n";
    cardFile << "Card Number: " << cardNumber << "\n";
    cardFile << "Account Number: " << accountNumber << "\n";
    cardFile << "CVV Number: " << cvvNumber << "\n";
    cardFile.close();

}
// Function to save client details to the database
void saveClientDetails(const Client& client) {
    std::ofstream userFile("users.txt", std::ios::app);
    if (!userFile.is_open()) {
        std::cerr << "Error opening user file.\n";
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
    userFile << "-----------------------------------------\n";
    userFile.close();
}
// Function to create a client database file if it doesn't exist
void createClientDatabaseFile() {
    std::fstream file("users.txt", std::ios::in);
    if (!file) {
        std::cout << "Client database file not found. Creating new file.\n";
        std::ofstream outFile("users.txt");
        if (!outFile) {
            std::cerr << "Error creating file.\n";
            return;
        }
        outFile.close();
        std::cout << "Client database file created successfully.\n";
    } else {
        //std::cout << "Client database file found.\n";
        file.close();
    }
}
// Function to create a transaction database file if it doesn't exist
void createTransactionDatabaseFile() {
    std::fstream file("transactions.txt", std::ios::in);
    if (!file) {
        std::cout << "Transaction database file not found. Creating new file.\n";
        std::ofstream outFile("transactions.txt");
        if (!outFile) {
            std::cerr << "Error creating file.\n";
            return;
        }
        outFile.close();
        std::cout << "Transaction database file created successfully.\n";
    } else {
        //std::cout << "Transaction database file found.\n";
        file.close();
    }
}
// Function to view client details with account number
void viewClientDetailsWithAccountNumber(Client& client, const std::string& accountNumber) {
     client.accountNumber = accountNumber;
    // Read file line by line
    std::ifstream inFile("users.txt");
    if (!inFile.good()) {
        std::cerr << "Error, opening file.\n";
        return;
    }
    std::string line;
    std::vector<std::string> record;
    bool found = false;
    while (std::getline(inFile, line)) {
        if (line == "----------------------------------------") {
            // Check if the buffered record contains the ID number
            bool hasId = false;
            for (const auto& l : record) {
                if (l.find("Account Number: " + accountNumber) != std::string::npos) {
                    std::cout << "Client details found:\n";
                    hasId = true;
                    break;
                }
            }
            // If found, print the record
            if (hasId) {
                for (const auto& l : record) {
                    std::cout << l << "\n";
                }
                std::cout << "----------------------------------------\n";
                found = true;
                break;
            }
            record.clear();
        } else {
            record.emplace_back(line);
        }
    }   
    inFile.close();

    // In case the file doesn't end with a separator, also check the last buffered record
    if (!found && !record.empty()) {
        bool hasId = false;
        for (const auto& l : record) {
            if (l.find("Account Number: " + accountNumber) != std::string::npos) {
                std::cout << "Client details found:\n";
                hasId = true;
                break;
            }
        }
        if (hasId) {
            for (const auto& l : record) {
                std::cout << l << "\n";
            }
            std::cout << "----------------------------------------\n";
            found = true;
        }
    }

    if (!found) {
        std::cerr << "Client not found.\n";
        return;
    }
    client.accountNumber = accountNumber;
}
// Function to view details
void viewClientDetails(Client& client) {
    std::cout << "Enter client's ID / Account number: ";
    std::string idNumber;
    std::string accountNumber;
    std::getline(std::cin, idNumber);
    while (!isValidIdNumber(idNumber)) {
        if (idNumber.length() == 10) {
            viewClientDetailsWithAccountNumber(client, idNumber);
            return;
        }
        std::cerr << "Invalid ID Number. Please enter a valid 13 digit ID or 10 digit Account Number.\n";
        std::cout << "Enter client's ID / Account Number: ";
        std::getline(std::cin, idNumber);

    }
    std::ifstream inFile ("users.txt");
    if (!inFile.good()) {
        std::cerr << "Error opening file\n";
        return;
    }
    client.idNumber = idNumber;
    // Read file line by line
    std::string line;
    std::vector<std::string> record;
    bool found = false;
    while (std::getline(inFile, line)) {
        if (line == "----------------------------------------") {
            // Check if the buffered record contains the ID number
            bool hasId = false;
            for (const auto& l : record) {
                if (l.find("ID Number: " + idNumber) != std::string::npos) {
                    std::cout << "Client details found:\n";
                    hasId = true;
                    break;
                }
            }
            // If found, print the record
            if (hasId) {
                for (const auto& l : record) {
                    std::cout << l << "\n";
                }
                std::cout << "----------------------------------------\n";
                found = true;
                break;
            }
            record.clear();
        } else {
            record.push_back(line);
        }
    }   
    inFile.close();

    // In case the file doesn't end with a separator, also check the last buffered record
    if (    !found && !record.empty()) {
            bool hasId = false;
            for (const auto& l : record) {
                if (l.find("ID Number: " + idNumber) != std::string::npos) {
                    std::cout << "Client details found:\n";
                    hasId = true;
                    break;
                }
            }
            if (hasId) {
                for (const auto& l : record) {
                    std::cout << l << "\n";
                }
                std::cout << "----------------------------------------\n";
                found = true;
            }
        }

        if (!found) {
            std::cerr << "Client not found.\n";
            return;
        }
}
// Function to update client details in the database
// Parse a Client record (list of lines) into a Client object
Client parseClient(const std::vector<std::string>& record) {
    Client c;
    for (const auto& line : record) {
        size_t colonPos = line.find(": ");
        if (colonPos == std::string::npos) {
            continue;
        }
        std::string key = line.substr(0, colonPos);
        std::string value = line.substr(colonPos + 2);

        if (key == "Title") c.title = value;
        else if (key == "First Name") c.firstName = value;
        else if (key == "Middle Name") c.middleName = value;
        else if (key == "Last Name") c.lastName = value;
        else if (key == "Gender") c.gender = value;
        else if (key == "Age") {
            try {
                c.age = std::stoi(value);
            } catch (...) {
                c.age = 0;
            }
        }
        else if (key == "Date of Birth") c.dateOfBirth = value;
        else if (key == "ID Number") c.idNumber = value;
        else if (key == "Marital Status") c.maritalStatus = value;
        else if (key == "Spouse First Name") c.spouseFirstName = value;
        else if (key == "Spouse Last Name") c.spouseLastName = value;
        else if (key == "Spouse Phone Number") c.spousePhoneNumber = value;
        else if (key == "Occupation") c.occupation = value;
        else if (key == "Nationality") c.nationality = value;
        else if (key == "Phone Number") c.phoneNumber = value;
        else if (key == "Email Address") c.emailAddress = value;
        else if (key == "House Number") c.houseNumber = value;
        else if (key == "Street Name") c.streetName = value;
        else if (key == "Town") c.town = value;
        else if (key == "City") c.city = value;
        else if (key == "Postal Code") c.postalCode = value;
        else if (key == "Province") c.province = value;
        else if (key == "Card Number") c.cardNumber = value;
        else if (key == "Account Number") c.accountNumber = value;
        else if (key == "CVV Number") c.cvvNumber = value;
        else if (key == "Pin Number") c.pinNumber = value;
    }
    return c;
}

// Format a Client object into a list of lines representing a record
std::vector<std::string> formatClientRecord(const Client& Client) {
    std::vector<std::string> lines;
    lines.push_back("Title: " + Client.title);
    lines.push_back("First Name: " + Client.firstName);
    lines.push_back("Middle Name: " + Client.middleName);
    lines.push_back("Last Name: " + Client.lastName);
    lines.push_back("Gender: " + Client.gender);
    lines.push_back("Age: " + std::to_string(Client.age) + " years");
    lines.push_back("Date of Birth: " + Client.dateOfBirth);
    lines.push_back("ID Number: " + Client.idNumber);
    lines.push_back("Marital Status: " + Client.maritalStatus);
    if (Client.maritalStatus == "Married") {
        lines.push_back("Spouse First Name: " + Client.spouseFirstName);
        lines.push_back("Spouse Last Name: " + Client.spouseLastName);
        lines.push_back("Spouse Phone Number: " + Client.spousePhoneNumber);
    }
    lines.push_back("Occupation: " + Client.occupation);
    lines.push_back("Nationality: " + Client.nationality);
    lines.push_back("Phone Number: " + Client.phoneNumber);
    lines.push_back("Email Address: " + Client.emailAddress);
    lines.push_back("House Number: " + Client.houseNumber);
    lines.push_back("Street Name: " + Client.streetName);
    lines.push_back("Town: " + Client.town);
    lines.push_back("City: " + Client.city);
    lines.push_back("Postal Code: " + Client.postalCode);
    lines.push_back("Province: " + Client.province);
    lines.push_back("Card Number: " + Client.cardNumber);
    lines.push_back("Account Number: " + Client.accountNumber);
    lines.push_back("CVV Number: " + Client.cvvNumber);
    lines.push_back("Pin Number: " + Client.pinNumber);
    lines.push_back("----------------------------------------");
    return lines;
}

std::vector<std::vector<std::string>> readAllRecords(const std::string& filename) {
    std::vector<std::vector<std::string>> records;
    std::ifstream inFile(filename);
    if (!inFile.good()) {
        return records;
    }
    std::vector<std::string> currentRecord;
    std::string line;
    while (std::getline(inFile, line)) {
        currentRecord.emplace_back(line);
        if (line == "----------------------------------------") {
            records.push_back(currentRecord);
            currentRecord.clear();
        }
    }
    if (!currentRecord.empty()) {
        records.push_back(currentRecord);
    }
    inFile.close();
    return records;
}

bool writeAllRecords(const std::string& filename, const std::vector<std::vector<std::string>>& records) {
    std::ofstream outFile(filename);
    if (!outFile.good()) {
        return false;
    }
    for (const auto& rec : records) {
        for (const auto& l : rec) {
            outFile << l << "\n";
        }
    }
    outFile.close();
    return true;
}

int findClientRecordIndex(const std::vector<std::vector<std::string>>& records, const std::string& idNumber) {
    if (idNumber.empty()) return -1;
    for (size_t i = 0; i < records.size(); ++i) {
        for (const auto& l : records[i]) {
            if (l == "ID Number: " + idNumber || l.find("ID Number: " + idNumber) != std::string::npos) {
                return static_cast<int>(i);
            }
        }
    }
    return -1;
}

// Enum for Client fields
enum class ClientField {
    Title,
    FirstName,
    MiddleName,
    LastName,
    Gender,
    Age,
    DateOfBirth,
    IdNumber,
    MaritalStatus,
    SpouseFirstName,
    SpouseLastName,
    SpousePhoneNumber,
    Occupation,
    Nationality,
    PhoneNumber,
    EmailAddress,
    HouseNumber,
    StreetName,
    Town,
    City,
    PostalCode,
    Province,
    CardNumber,
    AccountNumber,
    CvvNumber,
    PinNumber
};

struct FieldOption {
    ClientField field;
    std::string label;
    std::string currentValue;
};

std::vector<FieldOption> getFieldOptions(const Client& c) {
    std::vector<FieldOption> options;
    options.push_back({ClientField::Title, "Title", c.title});
    options.push_back({ClientField::FirstName, "First Name", c.firstName});
    options.push_back({ClientField::MiddleName, "Middle Name", c.middleName});
    options.push_back({ClientField::LastName, "Last Name", c.lastName});
    options.push_back({ClientField::Gender, "Gender", c.gender});
    options.push_back({ClientField::Age, "Age", std::to_string(c.age) + " years"});
    options.push_back({ClientField::DateOfBirth, "Date of Birth", c.dateOfBirth});
    options.push_back({ClientField::IdNumber, "ID Number", c.idNumber});
    options.push_back({ClientField::MaritalStatus, "Marital Status", c.maritalStatus});
    if (c.maritalStatus == "Married") {
        options.push_back({ClientField::SpouseFirstName, "Spouse First Name", c.spouseFirstName});
        options.push_back({ClientField::SpouseLastName, "Spouse Last Name", c.spouseLastName});
        options.push_back({ClientField::SpousePhoneNumber, "Spouse Phone Number", c.spousePhoneNumber});
    }
    options.push_back({ClientField::Occupation, "Occupation", c.occupation});
    options.push_back({ClientField::Nationality, "Nationality", c.nationality});
    options.push_back({ClientField::PhoneNumber, "Phone Number", c.phoneNumber});
    options.push_back({ClientField::EmailAddress, "Email Address", c.emailAddress});
    options.push_back({ClientField::HouseNumber, "House Number", c.houseNumber});
    options.push_back({ClientField::StreetName, "Street Name", c.streetName});
    options.push_back({ClientField::Town, "Town", c.town});
    options.push_back({ClientField::City, "City", c.city});
    options.push_back({ClientField::PostalCode, "Postal Code", c.postalCode});
    options.push_back({ClientField::Province, "Province", c.province});
    options.push_back({ClientField::CardNumber, "cardNumber of Residence", c.cardNumber});
    options.push_back({ClientField::AccountNumber, "accountNumber", c.accountNumber});
    options.push_back({ClientField::CvvNumber, "Flight Date", c.cvvNumber});
    options.push_back({ClientField::PinNumber, "Seat Class", c.pinNumber});
    return options;
}

void editSingleField(Client& Client, ClientField field, bool& modified) {
    switch (field) {
        case ClientField::Title: {
            std::cout << "Enter new Title (Mr/Ms/Dr etc.): ";
            std::string title;
            std::getline(std::cin, title);
            title = capitaliseFirstLetter(title);
            while (!isValidTitle(title)) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid title. Please enter valid title(Mr/Ms/Dr etc.)\n";
                std::cout << "Title: ";
                std::getline(std::cin, title);
                title = capitaliseFirstLetter(title);
            }
            Client.title = title;
            modified = true;
            std::cout << "Title updated successfully.\n";
            break;
        }
        case ClientField::FirstName: {
            std::cout << "Enter new First name: ";
            std::string firstName;
            std::getline(std::cin, firstName);
            firstName = capitaliseFirstLetter(firstName);
            while (!isValidString(firstName) || firstName.empty()) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid first name. Please enter valid first name(Letters only)\n";
                std::cout << "First name: ";
                std::getline(std::cin, firstName);
                firstName = capitaliseFirstLetter(firstName);
            }
            Client.firstName = firstName;
            modified = true;
            std::cout << "First name updated successfully.\n";
            break;
        }
        case ClientField::MiddleName: {
            std::cout << "Enter new Middle name (optional, press enter to leave blank): ";
            std::string middleName;
            std::getline(std::cin, middleName);
            middleName = capitaliseFirstLetter(middleName);
            while (!isValidString(middleName)) {
                if (std::cin.eof() || middleName.empty()) {
                    break;
                }
                std::cerr << "Invalid middle name. Please enter valid middle name(Letters only)\n";
                std::cout << "Middle name (optional): ";
                std::getline(std::cin, middleName);
                middleName = capitaliseFirstLetter(middleName);
            }
            Client.middleName = middleName;
            modified = true;
            std::cout << "Middle name updated successfully.\n";
            break;
        }
        case ClientField::LastName: {
            std::cout << "Enter new Last name: ";
            std::string lastName;
            std::getline(std::cin, lastName);
            lastName = capitaliseFirstLetter(lastName);
            while (!isValidString(lastName) || lastName.empty()) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid last name. Please enter valid last name(Letters only)\n";
                std::cout << "Last name: ";
                std::getline(std::cin, lastName);
                lastName = capitaliseFirstLetter(lastName);
            }
            Client.lastName = lastName;
            modified = true;
            std::cout << "Last name updated successfully.\n";
            break;
        }
        case ClientField::Gender: {
            std::cout << "Enter new Gender (Male/Female/Other): ";
            std::string gender;
            std::getline(std::cin, gender);
            gender = capitaliseFirstLetter(gender);
            while (!isValidGender(gender)) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid gender. Please enter Male, Female, or Other\n";
                std::cout << "Gender: ";
                std::getline(std::cin, gender);
                gender = capitaliseFirstLetter(gender);
            }
            Client.gender = gender;
            modified = true;
            std::cout << "Gender updated successfully.\n";
            break;
        }
        case ClientField::Age: {
            std::cout << "Enter new Age: ";
            int age;
            std::cin >> age;
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            while (std::cin.fail() || !isValidAge(age)) {
                if (std::cin.eof()) return;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cerr << "Invalid age. Please enter a valid age(Digits only)\n";
                std::cout << "Age: ";
                std::cin >> age;
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            }
            Client.age = age;
            modified = true;
            std::cout << "Age updated successfully.\n";
            break;
        }
        case ClientField::DateOfBirth: {
            std::cout << "Enter new Date of Birth (dd/mm/yyyy): ";
            std::string dateOfBirth;
            std::getline(std::cin, dateOfBirth);
            while (!isValidDateOfBirth(dateOfBirth)) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid date of birth. Please enter in DD/MM/YYYY format\n";
                std::cout << "Date of Birth: ";
                std::getline(std::cin, dateOfBirth);
            }
            Client.dateOfBirth = dateOfBirth;
            modified = true;
            std::cout << "Date of Birth updated successfully.\n";
            break;
        }
        case ClientField::IdNumber: {
            std::cout << "Enter new ID Number (13 digits): ";
            std::string newId;
            std::getline(std::cin, newId);
            while (!isValidIdNumber(newId)) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid ID Number. Please enter a 13-digit number\n";
                std::cout << "ID Number: ";
                std::getline(std::cin, newId);
            }
            Client.idNumber = newId;
            modified = true;
            std::cout << "ID Number updated successfully.\n";
            break;
        }
        case ClientField::MaritalStatus: {
            std::cout << "Enter new Marital Status (Single/Married/Divorced/Widowed/Separated): ";
            std::string maritalStatus;
            std::getline(std::cin, maritalStatus);
            maritalStatus = capitaliseFirstLetter(maritalStatus);
            while (!isValidMaritalStatus(maritalStatus)) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid marital status. Please enter Single, Married, Divorced, Widowed, or Separated\n";
                std::cout << "Marital Status: ";
                std::getline(std::cin, maritalStatus);
                maritalStatus = capitaliseFirstLetter(maritalStatus);
            }
            Client.maritalStatus = maritalStatus;
            if (maritalStatus == "Married") {
                std::cout << "Spouse First Name: ";
                std::string sFirst;
                std::getline(std::cin, sFirst);
                sFirst = capitaliseFirstLetter(sFirst);
                while (!isValidString(sFirst) || sFirst.empty()) {
                    if (std::cin.eof()) return;
                    std::cerr << "Invalid spouse first name. Please enter valid first name(Letters only)\n";
                    std::cout << "Spouse First Name: ";
                    std::getline(std::cin, sFirst);
                    sFirst = capitaliseFirstLetter(sFirst);
                }
                Client.spouseFirstName = sFirst;

                std::cout << "Spouse Last Name: ";
                std::string sLast;
                std::getline(std::cin, sLast);
                sLast = capitaliseFirstLetter(sLast);
                while (!isValidString(sLast) || sLast.empty()) {
                    if (std::cin.eof()) return;
                    std::cerr << "Invalid spouse last name. Please enter valid last name(Letters only)\n";
                    std::cout << "Spouse Last Name: ";
                    std::getline(std::cin, sLast);
                    sLast = capitaliseFirstLetter(sLast);
                }
                Client.spouseLastName = sLast;

                std::cout << "Spouse Phone Number (optional): ";
                std::string sPhone;
                std::getline(std::cin, sPhone);
                while (!isValidPhoneNumber(sPhone)) {
                    if (std::cin.eof() || sPhone.empty()) {
                        break;
                    }
                    std::cerr << "Invalid spouse phone number. Please enter valid phone number(10 Digits only) or leave blank\n";
                    std::cout << "Spouse Phone Number: ";
                    std::getline(std::cin, sPhone);
                }
                Client.spousePhoneNumber = sPhone;
            } else {
                Client.spouseFirstName.clear();
                Client.spouseLastName.clear();
                Client.spousePhoneNumber.clear();
            }
            modified = true;
            std::cout << "Marital Status updated successfully.\n";
            break;
        }
        case ClientField::SpouseFirstName: {
            std::cout << "Enter new Spouse First Name: ";
            std::string sFirst;
            std::getline(std::cin, sFirst);
            sFirst = capitaliseFirstLetter(sFirst);
            while (!isValidString(sFirst) || sFirst.empty()) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid spouse first name. Please enter valid first name(Letters only)\n";
                std::cout << "Spouse First Name: ";
                std::getline(std::cin, sFirst);
                sFirst = capitaliseFirstLetter(sFirst);
            }
            Client.spouseFirstName = sFirst;
            modified = true;
            std::cout << "Spouse First Name updated successfully.\n";
            break;
        }
        case ClientField::SpouseLastName: {
            std::cout << "Enter new Spouse Last Name: ";
            std::string sLast;
            std::getline(std::cin, sLast);
            sLast = capitaliseFirstLetter(sLast);
            while (!isValidString(sLast) || sLast.empty()) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid spouse last name. Please enter valid last name(Letters only)\n";
                std::cout << "Spouse Last Name: ";
                std::getline(std::cin, sLast);
                sLast = capitaliseFirstLetter(sLast);
            }
            Client.spouseLastName = sLast;
            modified = true;
            std::cout << "Spouse Last Name updated successfully.\n";
            break;
        }
        case ClientField::SpousePhoneNumber: {
            std::cout << "Enter new Spouse Phone Number (optional, leave blank to omit): ";
            std::string sPhone;
            std::getline(std::cin, sPhone);
            while (!isValidPhoneNumber(sPhone)) {
                if (std::cin.eof() || sPhone.empty()) {
                    break;
                }
                std::cerr << "Invalid spouse phone number. Please enter valid phone number(10 Digits only) or leave blank\n";
                std::cout << "Spouse Phone Number: ";
                std::getline(std::cin, sPhone);
            }
            Client.spousePhoneNumber = sPhone;
            modified = true;
            std::cout << "Spouse Phone Number updated successfully.\n";
            break;
        }
        case ClientField::Occupation: {
            std::cout << "Enter new Occupation (optional, leave blank to omit): ";
            std::string occ;
            std::getline(std::cin, occ);
            occ = capitaliseFirstLetter(occ);
            while (!isValidString(occ)) {
                if (std::cin.eof() || occ.empty()) {
                    break;
                }
                std::cerr << "Invalid occupation. Please enter valid occupation(Letters only) or leave blank.\n";
                std::cout << "Occupation: ";
                std::getline(std::cin, occ);
                occ = capitaliseFirstLetter(occ);
            }
            Client.occupation = occ;
            modified = true;
            std::cout << "Occupation updated successfully.\n";
            break;
        }
        case ClientField::Nationality: {
            std::cout << "Enter new Nationality: ";
            std::string nat;
            std::getline(std::cin, nat);
            nat = capitaliseFirstLetter(nat);
            while (!isValidString(nat) || nat.empty()) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid nationality. Please enter valid nationality(Letters only)\n";
                std::cout << "Nationality: ";
                std::getline(std::cin, nat);
                nat = capitaliseFirstLetter(nat);
            }
            Client.nationality = nat;
            modified = true;
            std::cout << "Nationality updated successfully.\n";
            break;
        }
        case ClientField::PhoneNumber: {
            std::cout << "Enter new Phone Number (optional, leave blank to omit): ";
            std::string phone;
            std::getline(std::cin, phone);
            while (!isValidPhoneNumber(phone)) {
                if (std::cin.eof() || phone.empty()) {
                    break;
                }
                std::cerr << "Invalid phone number. Please enter valid phone number(10 Digits only) or leave blank\n";
                std::cout << "Phone Number: ";
                std::getline(std::cin, phone);
            }
            Client.phoneNumber = phone;
            modified = true;
            std::cout << "Phone Number updated successfully.\n";
            break;
        }
        case ClientField::EmailAddress: {
            std::cout << "Enter new Email Address (optional, leave blank to omit): ";
            std::string email;
            std::getline(std::cin, email);
            while (!isValidEmailAddress(email)) {
                if (std::cin.eof() || email.empty()) {
                    break;
                }
                std::cerr << "Invalid email address. Please enter valid email address or leave blank\n";
                std::cout << "Email Address: ";
                std::getline(std::cin, email);
            }
            Client.emailAddress = email;
            modified = true;
            std::cout << "Email Address updated successfully.\n";
            break;
        }
        case ClientField::HouseNumber: {
            std::cout << "Enter new House Number: ";
            std::string houseNum;
            std::getline(std::cin, houseNum);
            while (houseNum.empty()) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid house number. Please enter valid house number\n";
                std::cout << "House Number: ";
                std::getline(std::cin, houseNum);
            }
            Client.houseNumber = houseNum;
            modified = true;
            std::cout << "House Number updated successfully.\n";
            break;
        }
        case ClientField::StreetName: {
            std::cout << "Enter new Street Name: ";
            std::string street;
            std::getline(std::cin, street);
            street = capitaliseFirstLetter(street);
            while (street.empty()) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid street name. Please enter valid street name\n";
                std::cout << "Street Name: ";
                std::getline(std::cin, street);
                street = capitaliseFirstLetter(street);
            }
            Client.streetName = street;
            modified = true;
            std::cout << "Street Name updated successfully.\n";
            break;
        }
        case ClientField::Town: {
            std::cout << "Enter new Town: ";
            std::string town;
            std::getline(std::cin, town);
            town = capitaliseFirstLetter(town);
            while (!isValidString(town) || town.empty()) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid town. Please enter valid town\n";
                std::cout << "Town: ";
                std::getline(std::cin, town);
                town = capitaliseFirstLetter(town);
            }
            Client.town = town;
            modified = true;
            std::cout << "Town updated successfully.\n";
            break;
        }
        case ClientField::City: {
            std::cout << "Enter new City: ";
            std::string city;
            std::getline(std::cin, city);
            city = capitaliseFirstLetter(city);
            while (!isValidString(city) || city.empty()) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid city. Please enter valid city\n";
                std::cout << "City: ";
                std::getline(std::cin, city);
                city = capitaliseFirstLetter(city);
            }
            Client.city = city;
            modified = true;
            std::cout << "City updated successfully.\n";
            break;
        }
        case ClientField::PostalCode: {
            std::cout << "Enter new Postal Code: ";
            std::string postalCode;
            std::getline(std::cin, postalCode);
            while (!isValidPostalCode(postalCode)) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid postal code. Please enter valid postal code\n";
                std::cout << "Postal Code: ";
                std::getline(std::cin, postalCode);
            }
            Client.postalCode = postalCode;
            modified = true;
            std::cout << "Postal Code updated successfully.\n";
            break;
        }
        case ClientField::Province: {
            std::cout << "Enter new Province: ";
            std::string prov;
            std::getline(std::cin, prov);
            prov = capitaliseFirstLetter(prov);
            while (!isValidProvince(prov)) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid province. Please enter valid province\n";
                std::cout << "Province: ";
                std::getline(std::cin, prov);
                prov = capitaliseFirstLetter(prov);
            }
            Client.province = prov;
            modified = true;
            std::cout << "Province updated successfully.\n";
            break;
        }
        case ClientField::CardNumber: {
            std::cout << "Enter new Card Number: ";
            std::string cardNumber;
            std::getline(std::cin, cardNumber);
            cardNumber = capitaliseFirstLetter(cardNumber);
            while (!isValidString(cardNumber) || cardNumber.empty()) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid Card Number. Please enter valid Card Number\n";
                std::cout << "Card Number of Residence: ";
                std::getline(std::cin, cardNumber);
                cardNumber = capitaliseFirstLetter(cardNumber);
            }
            Client.cardNumber = cardNumber;
            modified = true;
            std::cout << "Card Number updated successfully.\n";
            break;
        }
        case ClientField::AccountNumber: {
            std::cout << "Enter new Account Number: ";
            std::string accountNumber;
            std::getline(std::cin, accountNumber);
            accountNumber = capitaliseFirstLetter(accountNumber);
            while (!isValidString(accountNumber) || accountNumber.empty()) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid accountNumber. Please enter valid Account Number\n";
                std::cout << "Account Number: ";
                std::getline(std::cin, accountNumber);
                accountNumber = capitaliseFirstLetter(accountNumber);
            }
            Client.accountNumber = accountNumber;
            modified = true;
            std::cout << "Account Number updated successfully.\n";
            break;
        }
        case ClientField::CvvNumber: {
            std::cout << "Enter new Cvv Number: ";
            std::string cvvNumber;
            std::getline(std::cin, cvvNumber);
            while (!isValidString(cvvNumber)) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid Cvv Number. Please enter in valid Cvv Number (3 digits)\n";
                std::cout << "Cvv Number: ";
                std::getline(std::cin, cvvNumber);
            }
            Client.cvvNumber = cvvNumber;
            modified = true;
            std::cout << "Cvv Number updated successfully.\n";
            break;
        }
        case ClientField::PinNumber: {
            std::cout << "Enter new Pin Number: ";
            std::string pinNumber;
            std::getline(std::cin, pinNumber);
            while (pinNumber.empty()) {
                if (std::cin.eof()) return;
                std::cerr << "Invalid Pin Number. Please enter valid pin number.\n";
                std::cout << "Pin Number: ";
                std::getline(std::cin, pinNumber);
            }
            Client.pinNumber = pinNumber;
            modified = true;
            std::cout << "Pin Number updated successfully.\n";
            break;
        }
    }
}

// Function to edit Client details
void editDetails() {
    std::cout << "Editing Client details...\n";
    std::cout << "Enter the ID number to search for (13 digits): ";
    std::string idNumber;
    std::getline(std::cin, idNumber);
    while (!isValidIdNumber(idNumber)) {
        if (std::cin.eof()) return;
        std::cerr << "Invalid input. Please enter a valid ID number\n";
        std::cout << "Enter the ID number to search for (13 digits): ";
        std::getline(std::cin, idNumber);
    }

    std::vector<std::vector<std::string>> records = readAllRecords("Clients.txt");
    int targetIndex = findClientRecordIndex(records, idNumber);

    if (targetIndex == -1) {
        std::cerr << "Client not found.\n";
        return;
    }

    Client Client = parseClient(records[targetIndex]);
    bool modified = false;

    while (true) {
        std::cout << "\nClient details found:\n";
        std::cout << "----------------------------------------\n";
        std::vector<FieldOption> options = getFieldOptions(Client);
        for (size_t i = 0; i < options.size(); ++i) {
            std::cout << (i + 1) << ". " << options[i].label << ": " << options[i].currentValue << "\n";
        }
        std::cout << "----------------------------------------\n";
        std::cout << "0. Save and exit\n";
        std::cout << "Enter the line number you would like to edit (0 to save and exit): ";

        int choice;
        if (!(std::cin >> choice)) {
            if (std::cin.eof()) {
                return;
            }
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cerr << "Invalid choice. Please enter a valid number.\n";
            continue;
        }
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (choice == 0) {
            break;
        }

        if (choice < 1 || choice > static_cast<int>(options.size())) {
            std::cerr << "Invalid choice. Please enter a number between 0 and " << options.size() << ".\n";
            continue;
        }

        ClientField selectedField = options[choice - 1].field;
        editSingleField(Client, selectedField, modified);
    }

    if (modified) {
        records[targetIndex] = formatClientRecord(Client);
        if (!writeAllRecords("Clients.txt", records)) {
            std::cerr << "Error opening file for writing\n";
            return;
        }
        std::cout << "Client details updated successfully.\n";
    } else {
        std::cout << "No changes made.\n";
    }
}
// Function to collect client details
void collectClientDetails(Client& client) {
    std::cout << "Title: ";
    std::string title;
    std::getline(std::cin, title);
    title = capitaliseFirstLetter(title);
    while (!isValidTitle(title)) {
        std::cout << "Invalid title. Please enter a valid title (Mr, Ms, Miss, Mrs, Dr, Prof)\n";
        std::cout << "Title: ";
        std::getline(std::cin, title);
        title = capitaliseFirstLetter(title);
    }
    client.title = title;
    std::cout << "First Name: ";
    std::string firstName;
    std::getline(std::cin, firstName);
    firstName = capitaliseFirstLetter(firstName);
    while (!isValidString(firstName)) {
        std::cout << "Invalid first name. Please enter a valid first name.\n";
        std::cout << "First Name: ";
        std::getline(std::cin, firstName);
        firstName = capitaliseFirstLetter(firstName);
    }
    client.firstName = firstName;
    std::cout << "Middle Name: ";
    std::string middleName;
    std::getline(std::cin, middleName);
    middleName = capitaliseFirstLetter(middleName);
    while (!isValidString(middleName)) {
        if (middleName.empty()) {
            break; // Allow empty middle name
        }
        std::cout << "Invalid middle name. Please enter a valid middle name.\n";
        std::cout << "Middle Name: ";
        std::getline(std::cin, middleName);
        middleName = capitaliseFirstLetter(middleName);
    }
    client.middleName = middleName;
    std::cout << "Last Name: ";
    std::string lastName;
    std::getline(std::cin, lastName);
    lastName = capitaliseFirstLetter(lastName);
    while (!isValidString(lastName)) {
        std::cout << "Invalid last name. Please enter a valid last name.\n";
        std::cout << "Last Name: ";
        std::getline(std::cin, lastName);
        lastName = capitaliseFirstLetter(lastName);
    }
    client.lastName = lastName;
    std::cout << "Gender: ";
    std::string gender;
    std::getline(std::cin, gender);
    gender = capitaliseFirstLetter(gender);
    while (!isValidGender(gender)) {
        std::cout << "Invalid gender. Please enter a valid gender (Male, Female, Other).\n";
        std::cout << "Gender: ";
        std::getline(std::cin, gender);
        gender = capitaliseFirstLetter(gender);
    }
    client.gender = gender;
    std::cout << "Age: ";
    int age;
    std::cin >> age;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    while (!isValidAge(age)) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid age. Please enter a valid age.\n";
        std::cout << "Age: ";
        std::cin >> age;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }
    client.age = age;
    std::cout << "Date of Birth: ";
    std::string dateOfBirth;
    std::getline(std::cin, dateOfBirth);
    while (!isValidDateOfBirth(dateOfBirth)) {
        std::cout << "Invalid date of birth. Please enter a valid date of birth in the format dd/mm/yyyy.\n";
        std::cout << "Date of Birth: ";
        std::getline(std::cin, dateOfBirth);
    }
    client.dateOfBirth = dateOfBirth;
    std::cout << "ID Number: ";
    std::string idNumber;
    std::getline(std::cin, idNumber);
    while (!isValidIdNumber(idNumber)) {
        std::cout << "Invalid ID number. Please enter a valid ID number.\n";
        std::cout << "ID Number: ";
        std::getline(std::cin, idNumber);
    }
    client.idNumber = idNumber;
    std::cout << "Phone Number: ";
    std::string phoneNumber;
    std::getline(std::cin, phoneNumber);
    while (!isValidPhoneNumber(phoneNumber)) {
    if (phoneNumber.empty()){
	break; //Allow empty phone number
	}
        std::cout << "Invalid phone number. Please enter a valid phone number.\n";
        std::cout << "Phone Number: ";
        std::getline(std::cin, phoneNumber);
    }
    client.phoneNumber = phoneNumber;
    std::cout << "Email Address: ";
    std::string emailAddress;
    std::getline(std::cin, emailAddress);
    while (!isValidEmailAddress(emailAddress)) { 
    if (emailAddress.empty()){
        break; // Allow empty email address
        }
        std::cout << "Invalid email address. Please enter a valid email address.\n";
        std::cout << "Email Address: ";
        std::getline(std::cin, emailAddress);
    }
    client.emailAddress = emailAddress;
    std::string spouseFirstName;
    std::string spouseLastName;
    std::string spousePhoneNumber;
    std::cout << "Marital Status: ";
    std::string maritalStatus;
    std::getline(std::cin, maritalStatus);
    maritalStatus = capitaliseFirstLetter(maritalStatus);
    while (!isValidMaritalStatus(maritalStatus)) {
        std::cout << "Invalid marital status. Please enter a valid marital status (Single, Married, Divorced, Widowed).\n";
        std::cout << "Marital Status: ";
        std::getline(std::cin, maritalStatus);
        maritalStatus = capitaliseFirstLetter(maritalStatus);
    }
    if (maritalStatus == "Married") {
        std::cout << "Spouse First Name: ";
        std::string spouseFirstName;
        std::getline(std::cin, spouseFirstName);
        spouseFirstName = capitaliseFirstLetter(spouseFirstName);
        while (!isValidString(spouseFirstName)) {
            std::cout << "Invalid spouse first name. Please enter a valid spouse first name.\n";
            std::cout << "Spouse First Name: ";
            std::getline(std::cin, spouseFirstName);
            spouseFirstName = capitaliseFirstLetter(spouseFirstName);
        }
        client.spouseFirstName = spouseFirstName;
        std::cout << "Spouse Last Name: ";
        std::string spouseLastName;
        std::getline(std::cin, spouseLastName);
        spouseLastName = capitaliseFirstLetter(spouseLastName);
        while (!isValidString(spouseLastName)) {
            std::cout << "Invalid spouse last name. Please enter a valid spouse last name.\n";
            std::cout << "Spouse Last Name: ";
            std::getline(std::cin, spouseLastName);
            spouseLastName = capitaliseFirstLetter(spouseLastName);
        }
        client.spouseLastName = spouseLastName;
        std::cout << "Spouse Phone Number: ";
        std::string spousePhoneNumber;
        std::getline(std::cin, spousePhoneNumber);
        spousePhoneNumber = capitaliseFirstLetter(spousePhoneNumber);
        while (!isValidPhoneNumber(spousePhoneNumber)) {
            std::cout << "Invalid spouse phone number. Please enter a valid spouse phone number.\n";
            std::cout << "Spouse Phone Number: ";
            std::getline(std::cin, spousePhoneNumber);
            spousePhoneNumber = capitaliseFirstLetter(spousePhoneNumber);
        }
        client.spousePhoneNumber = spousePhoneNumber;
    }
    client.maritalStatus = maritalStatus;
    std::cout << "Occupation: ";
    std::string occupation;
    std::getline(std::cin, occupation);
    occupation = capitaliseFirstLetter(occupation);
    while (!isValidString(occupation)) {
        std::cout << "Invalid occupation. Please enter a valid occupation.\n";
        std::cout << "Occupation: ";
        std::getline(std::cin, occupation);
        occupation = capitaliseFirstLetter(occupation);
    }
    client.occupation = occupation;
    std::cout << "Nationality: ";
    std::string nationality;
    std::getline(std::cin, nationality);
    nationality = capitaliseFirstLetter(nationality);
    while (!isValidString(nationality)) {
        std::cout << "Invalid nationality. Please enter a valid nationality.\n";
        std::cout << "Nationality: ";
        std::getline(std::cin, nationality);
        nationality = capitaliseFirstLetter(nationality);
    }
    client.nationality = nationality;
    std::cout << "House Number: ";
    std::string houseNumber;
    std::getline(std::cin, houseNumber);
    houseNumber = capitaliseFirstLetter(houseNumber);
    while (houseNumber.empty()) {
        std::cout << "Invalid house number. Please enter a valid house number.\n";
        std::cout << "House Number: ";
        std::getline(std::cin, houseNumber);
        houseNumber = capitaliseFirstLetter(houseNumber);
    }
    client.houseNumber = houseNumber;
    std::cout << "Street Name: ";
    std::string streetName;
    std::getline(std::cin, streetName);
    streetName = capitaliseFirstLetter(streetName);
    while (streetName.empty()) {
        std::cout << "Invalid street name. Please enter a valid street name.\n";
        std::cout << "Street Name: ";
        std::getline(std::cin, streetName);
        streetName = capitaliseFirstLetter(streetName);
    }
    client.streetName = streetName;
    std::cout << "Town: ";
    std::string town;
    std::getline(std::cin, town);
    town = capitaliseFirstLetter(town);
    while (!isValidString(town)) {
        std::cerr << "Invalid town. Please enter a valid town.\n";
        std::cout << "Town: ";
        std::getline(std::cin, town);
        town = capitaliseFirstLetter(town);
    }
    client.town = town;
    std::cout << "City: ";
    std::string city;
    std::getline(std::cin, city);
    city = capitaliseFirstLetter(city);
    while (!isValidString(city)) {
        std::cout << "Invalid city. Please enter a valid city.\n";
        std::cout << "City: ";
        std::getline(std::cin, city);
        city = capitaliseFirstLetter(city);
    }
    client.city = city;
    std::cout << "Postal Code: ";
    std::string postalCode;
    std::getline(std::cin, postalCode);
    postalCode = capitaliseFirstLetter(postalCode);
    while (!isValidPostalCode(postalCode)) {
        std::cout << "Invalid postal code. Please enter a valid postal code.\n";
        std::cout << "Postal Code: ";
        std::getline(std::cin, postalCode);
        postalCode = capitaliseFirstLetter(postalCode);
    }
    client.postalCode = postalCode;
    std::cout << "Province: ";
    std::string province;
    std::getline(std::cin, province);
    province = capitaliseFirstLetter(province);
    while (!isValidProvince(province)) {
        std::cout << "Invalid province. Please enter a valid province.\n";
        std::cout << "Province: ";
        std::getline(std::cin, province);
        province = capitaliseFirstLetter(province);
    }
    client.province = province;
    allocateCard(client);
    saveClientDetails(client);
    std::cout << "Client details saved successfully.\n";
}

// Function to open a savelite account
void openSaveLiteAccount() {
    std::cout << "SaveLite Account\n";
    Client client;
    collectClientDetails(client);
}
// Function to open a savings account
void openSavingsAccount() {
    std::cout << "Savings Account\n";
    Client client;
    collectClientDetails(client);
}
// Function to open a student account
void openStudentAccount() {
    std::cout << "Student Account\n";
    Client client;
    collectClientDetails(client);
}
// Function for student account
void studentAccount() {
    std::cout << "Student Account\n";
    std::cout << "-----------------------------------------\n";
    std::cout << "1. Deposit\n";
    std::cout << "2. Withdraw\n";
    std::cout << "3. Check Balance\n";
    std::cout << "4. Open Student Account\n";
    std::cout << "5. View Client Details\n";
    std::cout << "6. Update Client Details\n";
    std::cout << "7. Delete Client Details\n";
    std::cout << "8. Search Database\n";
    std::cout << "9. Show Accounts\n";
    std::cout << "0. Back\n";
    std::cout << "Please make a selection: ";
    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    while (std::cin.fail() || choice < 0 || choice > 9) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input.\n";
        std::cout << "1. Deposit\n";
        std::cout << "2. Withdraw\n";
        std::cout << "3. Check Balance\n";
        std::cout << "4. Open Student Account\n";
        std::cout << "5. View Client Details\n";
        std::cout << "6. Update Client Details\n";
        std::cout << "7. Delete Client Details\n";
        std::cout << "8. Search Database\n";
        std::cout << "9. Show Accounts\n";
        std::cout << "0. Back\n";
        std::cout << "Please make a selection: ";
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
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
        Client client;
        viewClientDetails(client);
    } else if (choice == 6) {
        Client client;
        collectClientDetails(client);
        editDetails();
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
    std::cout << "SaveLite Account\n";
    std::cout << "-----------------------------------------\n";
    std::cout << "1. Deposit\n";
    std::cout << "2. Withdraw\n";
    std::cout << "3. Check Balance\n";
    std::cout << "4. Open SaveLite Account\n";
    std::cout << "5. View Client Details\n";
    std::cout << "6. Update Client Details\n";
    std::cout << "7. Delete Client Details\n";
    std::cout << "8. Search Database\n";
    std::cout << "9. Show Accounts\n";
    std::cout << "0. Back\n";
    std::cout << "Please make a selection: ";
    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    while (std::cin.fail() || choice < 0 || choice > 9) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input.\n";
        std::cout << "1. Deposit\n";
        std::cout << "2. Withdraw\n";
        std::cout << "3. Check Balance\n";
        std::cout << "4. Open SaveLite Account\n";
        std::cout << "5. View Client Details\n";
        std::cout << "6. Update Client Details\n";
        std::cout << "7. Delete Client Details\n";
        std::cout << "8. Search Database\n";
        std::cout << "9. Show Accounts\n";
        std::cout << "0. Back\n";
        std::cout << "Please make a selection: ";
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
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
        Client client;
        viewClientDetails(client);
    } else if (choice == 6) {
        editDetails();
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
    std::cout << "Savings Account\n";
    std::cout << "-----------------------------------------\n";
    std::cout << "1. Deposit\n";
    std::cout << "2. Withdraw\n";
    std::cout << "3. Check Balance\n";
    std::cout << "4. Open Savings Account\n";
    std::cout << "5. View Client Details\n";
    std::cout << "6. Update Client Details\n";
    std::cout << "7. Delete Client Details\n";
    std::cout << "8. Search Database\n";
    std::cout << "9. Show Accounts\n";
    std::cout << "0. Back\n";
    std::cout << "Please make a selection: ";
    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    while (std::cin.fail() || choice < 0 || choice > 9) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input.\n";
        std::cout << "1. Deposit\n";
        std::cout << "2. Withdraw\n";
        std::cout << "3. Check Balance\n";
        std::cout << "4. Open Savings Account\n";
        std::cout << "5. View Client Details\n";
        std::cout << "6. Update Client Details\n";
        std::cout << "7. Delete Client Details\n";
        std::cout << "8. Search Database\n";
        std::cout << "9. Show Accounts\n";
        std::cout << "0. Back\n";
        std::cout << "Please make a selection: ";
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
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
        Client client;
        viewClientDetails(client);
    } else if (choice == 6) {
        editDetails();
    } else if (choice == 7) {
        Client client;
        deleteClientDetailsWithIdNumber(client);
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
    std::cout << "1. Savings Account\n";
    std::cout << "2. SaveLite Account\n";
    std::cout << "3. Student Account\n";
    std::cout << "0. Back\n";
    std::cout << "Please make a selection: ";
    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    while (std::cin.fail() || choice < 0 || choice > 3) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input.\n";
        std::cout << "1. Savings Account\n";
        std::cout << "2. SaveLite Account\n";
        std::cout << "3. Student Account\n";
        std::cout << "0. Back\n";
        std::cout << "Please make a selection: ";
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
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
    std::cout << "Welcome to Manzini City Bank\n";
    while (true) {
    createClientDatabaseFile();    
    createTransactionDatabaseFile();
    std::cout << "1. Personal Accounts\n";
    std::cout << "2. Business Accounts\n";
    std::cout << "3. Personal Loans\n";
    std::cout << "4. Business Loans\n";
    std::cout << "5. Investments\n";
    std::cout << "0. Exit\n";
    std::cout << "Please make a selection: ";
    int choice;
    std::cin >> choice;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    while (std::cin.fail() || choice < 0 || choice > 5) {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "Invalid input.\n";
        std::cout << "1. Personal Accounts\n";
        std::cout << "2. Business Accounts\n";
        std::cout << "3. Personal Loans\n";
        std::cout << "4. Business Loans\n";
        std::cout << "5. Investments\n";
        std::cout << "0. Exit\n";
        std::cout << "Please make a selection: ";
        std::cin >> choice;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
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
        std::cout << "Closing the program. Goodbye!\n";
        exit(0);
    }
    }
    return 0;
}
