#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <iomanip>
#include <limits>
using namespace std;
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define CYAN    "\033[36m"
#define BOLD    "\033[1m"
const string DB_FILE = "users.db"; 
string hashPassword(const string& password) {
    const int SECRET_KEY = 42;  
    stringstream hashed;
    for (char ch : password) {
        hashed << hex << setw(2) << setfill('0') << (int)(ch ^ SECRET_KEY);
    }
    return hashed.str();
}
void printBanner() {
    cout << CYAN << BOLD;
    cout <<"SecureVault Auth System\n";
    cout << RESET;
}
void printSuccess(const string& msg) {
    cout << GREEN <<msg << RESET << "\n";
}
void printError(const string& msg) {
    cout << RED <<msg << RESET << "\n";
}
void printInfo(const string& msg) {
    cout << YELLOW << msg << RESET << "\n";
}
bool isValidUsername(const string& username) {
    if (username.length() < 3 || username.length() > 20) {
        printError("Username must be 3-20 characters long.");
        return false;
    }
    for (char ch : username) {
        if (!isalnum(ch) && ch != '_') {
            printError("Username can only contain letters, numbers, or '_'.");
            return false;
        }
    }
    return true;
}
bool isValidPassword(const string& password) {
    if (password.length() < 6) {
        printError("Password must be at least 6 characters long.");
        return false;
    }
    bool hasUpper = false, hasDigit = false;
    for (char ch : password) {
        if (isupper(ch)) hasUpper = true;
        if (isdigit(ch)) hasDigit = true;
    }
    if (!hasUpper) {
        printError("Password must contain at least one uppercase letter.");
        return false;
    }
    if (!hasDigit) {
        printError("Password must contain at least one digit.");
        return false;
    }
    return true;
}
bool usernameExists(const string& username) {
    ifstream file(DB_FILE);
    if (!file.is_open()) return false;  
    string line;
    while (getline(file, line)) {
        // Each line format: "username:hashedPassword"
        string storedUser = line.substr(0, line.find(':'));
        if (storedUser == username) {
            file.close();
            return true;
        }
    }
    file.close();
    return false;
}
void registerUser() {
    cout << BOLD << "\n  [ REGISTER ]\n" << RESET;
    string username, password, confirm;
    cout << "  Enter username  : ";
    cin >> username;
    if (!isValidUsername(username)) return;
    if (usernameExists(username)) {
        printError("Username '" + username + "' is already taken. Try another.");
        return;
    }
    cout << "  Enter password  : ";
    cin >> password;
    if (!isValidPassword(password)) return;
    cout << "  Confirm password: ";
    cin >> confirm;
    if (password != confirm) {
        printError("Passwords do not match!");
        return;
    }
    ofstream file(DB_FILE, ios::app); 
    if (!file.is_open()) {
        printError("Could not open database file!");
        return;
    }
    file << username << ":" << hashPassword(password) << "\n";
    file.close();
    printSuccess("Account created! Welcome, " + username + "!");
}
void loginUser() {
    cout << BOLD << "\n  [ LOGIN ]\n" << RESET;
    string username, password;
    cout << "  Enter username : ";
    cin >> username;
    cout << "  Enter password : ";
    cin >> password;
    ifstream file(DB_FILE);
    if (!file.is_open()) {
        printError("No users found. Please register first.");
        return;
    }
    string hashedInput = hashPassword(password);
    string line;
    bool found = false;
    while (getline(file, line)) {
        size_t sep = line.find(':');
        if (sep == string::npos) continue;
        string storedUser = line.substr(0, sep);
        string storedHash = line.substr(sep + 1);
        if (storedUser == username && storedHash == hashedInput) {
            found = true;
            break;
        }
    }
    file.close();
    if (found) {
        cout << GREEN << BOLD;
        cout <<"Login Successful!\n";
        cout << "Welcome back, " << username <<"!\n";
        cout << RESET;
    } else {
        printError("Invalid username or password.");
    }
}
int main() {
    printBanner();
    int choice;
    do {
        cout << BOLD << "\n  MENU\n" << RESET;
        cout << "  [1] Register\n";
        cout << "  [2] Login\n";
        cout << "  [3] Exit\n";
        cout << "  Your choice: ";
        cin >> choice;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            printError("Please enter a valid number.");
            continue;
        }

        switch (choice) {
            case 1: registerUser(); break;
            case 2: loginUser();    break;
            case 3: printInfo("Goodbye! Stay secure."); break;
            default: printError("Invalid choice. Pick 1, 2, or 3.");
        }

    } while (choice != 3);

    return 0;
}