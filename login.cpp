#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <limits>
#include <cctype>

using namespace std;

// Class to handle User Authentication and File Operations
class AuthSystem {
private:
    string username;
    string password;

    // Helper function to check if a file/username already exists
    bool isUsernameDuplicate(const string& user) {
        string filename = user + ".txt";
        ifstream file(filename);
        return file.good(); // Returns true if file exists
    }

    // Basic Username Validation (Alphanumeric and min 4 characters)
    bool isValidUsername(const string& user) {
        if (user.length() < 4) return false;
        for (char ch : user) {
            if (!isalnum(ch)) return false;
        }
        return true;
    }

    // Simple Encryption Algorithm (Caesar Cipher) for security
    string encryptPassword(string pass) {
        for (int i = 0; i < pass.length(); i++) {
            pass[i] = pass[i] + 5; // Shifts characters by 5
        }
        return pass;
    }

public:
    // Feature 1: User Registration Logic
    void registerUser() {
        cout << "\n------------------------------------" << endl;
        cout << "        NEW USER REGISTRATION       " << endl;
        cout << "------------------------------------" << endl;
        
        cout << "Enter a unique Username (no spaces): ";
        cin >> username;

        // Validate username format
        if (!isValidUsername(username)) {
            cout << "\n[X] Error: Invalid username! Must be alphanumeric & at least 4 chars.\n";
            return;
        }

        // Check for duplicate username
        if (isUsernameDuplicate(username)) {
            cout << "\n[X] Error: Username already exists! Try another one.\n";
            return;
        }

        cout << "Enter a strong Password: ";
        cin >> password;

        if (password.length() < 6) {
            cout << "\n[X] Error: Password too short! Must be at least 6 characters.\n";
            return;
        }

        // Encrypting password before saving
        string securePassword = encryptPassword(password);

        // Storing details in a file (one file per user)
        string filename = username + ".txt";
        ofstream file(filename);
        
        if (file.is_open()) {
            file << username << endl;
            file << securePassword << endl;
            file.close();
            cout << "\n[V] Success: Account created successfully!\n";
        } else {
            cout << "\n[X] System Error: Unable to allocate database file.\n";
        }
    }

    // Feature 2: User Login and Verification Logic
    bool loginUser() {
        string logUser, logPass;
        string savedUser, savedPass;

        cout << "\n------------------------------------" << endl;
        cout << "            SECURE LOGIN            " << endl;
        cout << "------------------------------------" << endl;
        
        cout << "Enter Username: ";
        cin >> logUser;
        cout << "Enter Password: ";
        cin >> logPass;

        string filename = logUser + ".txt";

        // Check if user file exists
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "\n[X] Error: Username not found!\n";
            return false;
        }

        // Reading data from file
        getline(file, savedUser);
        getline(file, savedPass);
        file.close();

        // Encrypt input password to compare with stored encrypted password
        if (logUser == savedUser && encryptPassword(logPass) == savedPass) {
            cout << "\n[V] Success: Login verified successfully!\n";
            return true;
        } else {
            cout << "\n[X] Error: Incorrect password!\n";
            return false;
        }
    }
};

int main() {
    AuthSystem system;
    int choice;

    while (true) {
        cout << "\n=========================================" << endl;
        cout << "        NEXUS SECURE AUTH GATEWAY        " << endl;
        cout << "=========================================" << endl;
        cout << "==== GATEWAY MENU ====" << endl;
        cout << "1. Register New Account" << endl;
        cout << "2. Account Login" << endl;
        cout << "3. Exit System" << endl;
        cout << "Select Option (1-3): ";
        cin >> choice;

        // Handle invalid inputs (like entering alphabets by mistake)
        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\n[X] Invalid choice! Please enter a number between 1 and 3.\n";
            continue;
        }

        switch (choice) {
            case 1:
                system.registerUser();
                break;
            case 2:
                if (system.loginUser()) {
                    cout << "\n>>> Welcome to the Secure Dashboard! <<<\n";
                } else {
                    cout << "\n>>> Access Denied! <<<\n";
                }
                break;
            case 3:
                cout << "\nExiting System. Thank you for using Nexus Secure Auth Gateway!\n";
                return 0;
            default:
                cout << "\n[X] Invalid option! Please choose 1, 2, or 3.\n";
        }
    }
    return 0;
}
