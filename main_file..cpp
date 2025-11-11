#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <limits>
#include <algorithm>
#include <ctime>

using namespace std;

// User structure to store user information
struct User {
    string username;
    string password;
    string email;
    string fullName;
    string registrationDate;
};

class LoginSystem {
private:
    const string usersFile = "users.txt";
    const string logsFile = "activity_logs.txt";
    User currentUser;
    bool isLoggedIn;
    
    // Simple hash function for password (basic obfuscation)
    string simpleHash(const string& password) {
        string hashed = "";
        for (char c : password) {
            hashed += to_string(static_cast<int>(c) * 7 + 13);
            hashed += "-";
        }
        return hashed;
    }
    
    // Get current date and time
    string getCurrentDateTime() {
        time_t now = time(0);
        char* dt = ctime(&now);
        string dateTime(dt);
        dateTime.pop_back(); // Remove newline
        return dateTime;
    }
    
    // Log activity
    void logActivity(const string& activity) {
        ofstream logFile(logsFile, ios::app);
        if (logFile.is_open()) {
            logFile << "[" << getCurrentDateTime() << "] " << activity << "\n";
            logFile.close();
        }
    }
    
    // Check if username exists
    bool usernameExists(const string& username) {
        ifstream file(usersFile);
        if (!file.is_open()) return false;
        
        string line;
        while (getline(file, line)) {
            if (line == "USERNAME:" + username) {
                file.close();
                return true;
            }
        }
        file.close();
        return false;
    }
    
    // Validate email format
    bool isValidEmail(const string& email) {
        size_t atPos = email.find('@');
        size_t dotPos = email.find('.', atPos);
        return (atPos != string::npos && dotPos != string::npos && 
                atPos > 0 && dotPos > atPos + 1 && dotPos < email.length() - 1);
    }
    
    // Validate username (alphanumeric, 3-20 chars)
    bool isValidUsername(const string& username) {
        if (username.length() < 3 || username.length() > 20) return false;
        
        for (char c : username) {
            if (!isalnum(c) && c != '_') return false;
        }
        return true;
    }
    
    // Validate password strength
    bool isStrongPassword(const string& password) {
        if (password.length() < 6) return false;
        
        bool hasUpper = false, hasLower = false, hasDigit = false;
        
        for (char c : password) {
            if (isupper(c)) hasUpper = true;
            if (islower(c)) hasLower = true;
            if (isdigit(c)) hasDigit = true;
        }
        
        return hasUpper && hasLower && hasDigit;
    }
    
    // Save user to file
    bool saveUser(const User& user) {
        ofstream file(usersFile, ios::app);
        if (!file.is_open()) {
            cout << "Error: Could not open file for writing!\n";
            return false;
        }
        
        file << "USERNAME:" << user.username << "\n";
        file << "PASSWORD:" << simpleHash(user.password) << "\n";
        file << "EMAIL:" << user.email << "\n";
        file << "FULLNAME:" << user.fullName << "\n";
        file << "REGDATE:" << user.registrationDate << "\n";
        file << "---END---\n";
        
        file.close();
        return true;
    }
    
    // Load user from file
    bool loadUser(const string& username, const string& password, User& user) {
        ifstream file(usersFile);
        if (!file.is_open()) return false;
        
        string line;
        bool userFound = false;
        string hashedPassword = simpleHash(password);
        
        while (getline(file, line)) {
            if (line == "USERNAME:" + username) {
                userFound = true;
                user.username = username;
                
                // Read password
                getline(file, line);
                if (line != "PASSWORD:" + hashedPassword) {
                    file.close();
                    return false;
                }
                user.password = password;
                
                // Read email
                getline(file, line);
                user.email = line.substr(6); // Skip "EMAIL:"
                
                // Read full name
                getline(file, line);
                user.fullName = line.substr(9); // Skip "FULLNAME:"
                
                // Read registration date
                getline(file, line);
                user.registrationDate = line.substr(8); // Skip "REGDATE:"
                
                file.close();
                return true;
            }
        }
        
        file.close();
        return false;
    }

public:
    LoginSystem() : isLoggedIn(false) {}
    
    // Register new user
    void registerUser() {
        cout << "\n" << string(60, '=') << "\n";
        cout << "                 USER REGISTRATION\n";
        cout << string(60, '=') << "\n";
        
        User newUser;
        
        // Username input with validation
        while (true) {
            cout << "\nEnter username (3-20 characters, alphanumeric): ";
            cin >> newUser.username;
            
            if (!isValidUsername(newUser.username)) {
                cout << "Invalid username! Must be 3-20 characters, alphanumeric only.\n";
                continue;
            }
            
            if (usernameExists(newUser.username)) {
                cout << "Username already exists! Please choose another.\n";
                continue;
            }
            
            break;
        }
        
        // Password input with validation
        while (true) {
            cout << "\nEnter password (min 6 chars, must include uppercase, lowercase, digit): ";
            cin >> newUser.password;
            
            if (!isStrongPassword(newUser.password)) {
                cout << "Weak password! Must be at least 6 characters with:\n";
                cout << "  - At least one uppercase letter\n";
                cout << "  - At least one lowercase letter\n";
                cout << "  - At least one digit\n";
                continue;
            }
            
            string confirmPassword;
            cout << "Confirm password: ";
            cin >> confirmPassword;
            
            if (newUser.password != confirmPassword) {
                cout << "Passwords do not match! Please try again.\n";
                continue;
            }
            
            break;
        }
        
        // Email input with validation
        while (true) {
            cout << "\nEnter email address: ";
            cin >> newUser.email;
            
            if (!isValidEmail(newUser.email)) {
                cout << "Invalid email format! Please enter a valid email.\n";
                continue;
            }
            break;
        }
        
        // Full name input
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\nEnter full name: ";
        getline(cin, newUser.fullName);
        
        newUser.registrationDate = getCurrentDateTime();
        
        if (saveUser(newUser)) {
            cout << "\n" << string(60, '-') << "\n";
            cout << "✓ Registration successful!\n";
            cout << "Username: " << newUser.username << "\n";
            cout << "Email: " << newUser.email << "\n";
            cout << "Registration Date: " << newUser.registrationDate << "\n";
            cout << string(60, '-') << "\n";
            
            logActivity("New user registered: " + newUser.username);
        } else {
            cout << "\n✗ Registration failed! Please try again.\n";
        }
    }
    
    // Login user
    bool login() {
        cout << "\n" << string(60, '=') << "\n";
        cout << "                    USER LOGIN\n";
        cout << string(60, '=') << "\n";
        
        string username, password;
        int attempts = 0;
        const int maxAttempts = 3;
        
        while (attempts < maxAttempts) {
            cout << "\nEnter username: ";
            cin >> username;
            
            cout << "Enter password: ";
            cin >> password;
            
            if (loadUser(username, password, currentUser)) {
                isLoggedIn = true;
                cout << "\n" << string(60, '-') << "\n";
                cout << "✓ Login successful!\n";
                cout << "Welcome back, " << currentUser.fullName << "!\n";
                cout << string(60, '-') << "\n";
                
                logActivity("User logged in: " + currentUser.username);
                return true;
            } else {
                attempts++;
                cout << "\n✗ Invalid username or password!\n";
                cout << "Attempts remaining: " << (maxAttempts - attempts) << "\n";
                
                logActivity("Failed login attempt for username: " + username);
                
                if (attempts >= maxAttempts) {
                    cout << "\nToo many failed attempts. Please try again later.\n";
                    return false;
                }
            }
        }
        
        return false;
    }
    
    // Logout user
    void logout() {
        if (isLoggedIn) {
            logActivity("User logged out: " + currentUser.username);
            cout << "\n✓ Logged out successfully. Goodbye, " << currentUser.fullName << "!\n";
            isLoggedIn = false;
            currentUser = User();
        } else {
            cout << "\nNo user is currently logged in.\n";
        }
    }
    
    // Display user profile
    void viewProfile() {
        if (!isLoggedIn) {
            cout << "\n✗ Please login first to view profile!\n";
            return;
        }
        
        cout << "\n" << string(60, '=') << "\n";
        cout << "                   USER PROFILE\n";
        cout << string(60, '=') << "\n";
        cout << "\nUsername       : " << currentUser.username << "\n";
        cout << "Full Name      : " << currentUser.fullName << "\n";
        cout << "Email          : " << currentUser.email << "\n";
        cout << "Registered On  : " << currentUser.registrationDate << "\n";
        cout << "Account Status : Active\n";
        cout << string(60, '=') << "\n";
    }
    
    // Change password
    void changePassword() {
        if (!isLoggedIn) {
            cout << "\n✗ Please login first to change password!\n";
            return;
        }
        
        cout << "\n" << string(60, '=') << "\n";
        cout << "                 CHANGE PASSWORD\n";
        cout << string(60, '=') << "\n";
        
        string oldPassword, newPassword, confirmPassword;
        
        cout << "\nEnter current password: ";
        cin >> oldPassword;
        
        if (oldPassword != currentUser.password) {
            cout << "\n✗ Incorrect current password!\n";
            logActivity("Failed password change attempt for: " + currentUser.username);
            return;
        }
        
        while (true) {
            cout << "\nEnter new password: ";
            cin >> newPassword;
            
            if (!isStrongPassword(newPassword)) {
                cout << "Weak password! Must be at least 6 characters with uppercase, lowercase, and digit.\n";
                continue;
            }
            
            if (newPassword == oldPassword) {
                cout << "New password must be different from current password!\n";
                continue;
            }
            
            cout << "Confirm new password: ";
            cin >> confirmPassword;
            
            if (newPassword != confirmPassword) {
                cout << "Passwords do not match!\n";
                continue;
            }
            
            break;
        }
        
        // Update password in file
        ifstream inFile(usersFile);
        ofstream tempFile("temp.txt");
        
        if (!inFile.is_open() || !tempFile.is_open()) {
            cout << "\n✗ Error updating password!\n";
            return;
        }
        
        string line;
        bool updating = false;
        
        while (getline(inFile, line)) {
            if (line == "USERNAME:" + currentUser.username) {
                updating = true;
                tempFile << line << "\n";
                getline(inFile, line); // Read old password line
                tempFile << "PASSWORD:" << simpleHash(newPassword) << "\n";
                continue;
            }
            
            if (updating && line == "---END---") {
                updating = false;
            }
            
            tempFile << line << "\n";
        }
        
        inFile.close();
        tempFile.close();
        
        remove(usersFile.c_str());
        rename("temp.txt", usersFile.c_str());
        
        currentUser.password = newPassword;
        
        cout << "\n✓ Password changed successfully!\n";
        logActivity("Password changed for user: " + currentUser.username);
    }
    
    // Check if logged in
    bool checkLoginStatus() {
        return isLoggedIn;
    }
    
    // Display all users (admin feature)
    void viewAllUsers() {
        cout << "\n" << string(60, '=') << "\n";
        cout << "               REGISTERED USERS\n";
        cout << string(60, '=') << "\n";
        
        ifstream file(usersFile);
        if (!file.is_open()) {
            cout << "\nNo users registered yet.\n";
            return;
        }
        
        string line;
        int userCount = 0;
        
        while (getline(file, line)) {
            if (line.find("USERNAME:") == 0) {
                userCount++;
                cout << "\n" << userCount << ". " << line.substr(9);
                
                getline(file, line); // Skip password
                getline(file, line); // Email
                cout << " | " << line.substr(6);
                
                getline(file, line); // Full name
                cout << " | " << line.substr(9) << "\n";
            }
        }
        
        file.close();
        cout << "\nTotal Users: " << userCount << "\n";
        cout << string(60, '=') << "\n";
    }
};

void displayMainMenu() {
    cout << "\n" << string(60, '=') << "\n";
    cout << "          LOGIN & REGISTRATION SYSTEM - MAIN MENU\n";
    cout << string(60, '=') << "\n";
    cout << "1. Register New Account\n";
    cout << "2. Login\n";
    cout << "3. View All Registered Users\n";
    cout << "4. View Test Cases\n";
    cout << "5. Exit\n";
    cout << string(60, '=') << "\n";
    cout << "Enter your choice: ";
}

void displayUserMenu() {
    cout << "\n" << string(60, '=') << "\n";
    cout << "                    USER DASHBOARD\n";
    cout << string(60, '=') << "\n";
    cout << "1. View Profile\n";
    cout << "2. Change Password\n";
    cout << "3. Logout\n";
    cout << string(60, '=') << "\n";
    cout << "Enter your choice: ";
}

void displayTestCases() {
    cout << "\n" << string(70, '=') << "\n";
    cout << "                    SAMPLE TEST CASES\n";
    cout << string(70, '=') << "\n";
    
    cout << "\n--- TEST CASE 1: Successful Registration ---\n";
    cout << "Username: john_doe\n";
    cout << "Password: Pass123\n";
    cout << "Confirm Password: Pass123\n";
    cout << "Email: john@example.com\n";
    cout << "Full Name: John Doe\n";
    cout << "Expected: ✓ Registration successful\n";
    
    cout << "\n--- TEST CASE 2: Invalid Username ---\n";
    cout << "Username: ab (too short)\n";
    cout << "Expected: ✗ Invalid username! Must be 3-20 characters\n";
    
    cout << "\n--- TEST CASE 3: Weak Password ---\n";
    cout << "Username: alice_smith\n";
    cout << "Password: pass (no uppercase, no digit)\n";
    cout << "Expected: ✗ Weak password! Must include uppercase, lowercase, digit\n";
    
    cout << "\n--- TEST CASE 4: Password Mismatch ---\n";
    cout << "Password: Pass123\n";
    cout << "Confirm Password: Pass456\n";
    cout << "Expected: ✗ Passwords do not match!\n";
    
    cout << "\n--- TEST CASE 5: Invalid Email ---\n";
    cout << "Email: invalidemail.com (missing @)\n";
    cout << "Expected: ✗ Invalid email format!\n";
    
    cout << "\n--- TEST CASE 6: Duplicate Username ---\n";
    cout << "Username: john_doe (already exists)\n";
    cout << "Expected: ✗ Username already exists! Please choose another.\n";
    
    cout << "\n--- TEST CASE 7: Successful Login ---\n";
    cout << "Username: john_doe\n";
    cout << "Password: Pass123\n";
    cout << "Expected: ✓ Login successful! Welcome back, John Doe!\n";
    
    cout << "\n--- TEST CASE 8: Failed Login ---\n";
    cout << "Username: john_doe\n";
    cout << "Password: WrongPass (incorrect password)\n";
    cout << "Expected: ✗ Invalid username or password! (3 attempts max)\n";
    
    cout << "\n--- TEST CASE 9: Change Password ---\n";
    cout << "Current Password: Pass123\n";
    cout << "New Password: NewPass456\n";
    cout << "Confirm Password: NewPass456\n";
    cout << "Expected: ✓ Password changed successfully!\n";
    
    cout << "\n--- TEST CASE 10: View Profile ---\n";
    cout << "After logging in, select 'View Profile'\n";
    cout << "Expected: Display username, email, full name, registration date\n";
    
    cout << "\n" << string(70, '=') << "\n";
    cout << "QUICK TEST SEQUENCE:\n";
    cout << "1. Register: username=testuser, password=Test123, email=test@test.com\n";
    cout << "2. Login with same credentials\n";
    cout << "3. View profile\n";
    cout << "4. Change password\n";
    cout << "5. Logout\n";
    cout << "6. Login with new password\n";
    cout << string(70, '=') << "\n";
}

int main() {
    LoginSystem system;
    int choice;
    
    cout << "\n" << string(60, '*') << "\n";
    cout << "      WELCOME TO LOGIN & REGISTRATION SYSTEM\n";
    cout << string(60, '*') << "\n";
    
    while (true) {
        if (!system.checkLoginStatus()) {
            displayMainMenu();
            cin >> choice;
            
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\n✗ Invalid input! Please enter a number.\n";
                continue;
            }
            
            switch (choice) {
                case 1:
                    system.registerUser();
                    break;
                case 2:
                    system.login();
                    break;
                case 3:
                    system.viewAllUsers();
                    break;
                case 4:
                    displayTestCases();
                    break;
                case 5:
                    cout << "\nThank you for using the system. Goodbye!\n";
                    return 0;
                default:
                    cout << "\n✗ Invalid choice! Please try again.\n";
            }
        } else {
            displayUserMenu();
            cin >> choice;
            
            if (cin.fail()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\n✗ Invalid input! Please enter a number.\n";
                continue;
            }
            
            switch (choice) {
                case 1:
                    system.viewProfile();
                    break;
                case 2:
                    system.changePassword();
                    break;
                case 3:
                    system.logout();
                    break;
                default:
                    cout << "\n✗ Invalid choice! Please try again.\n";
            }
        }
    }
    
    return 0;
}
