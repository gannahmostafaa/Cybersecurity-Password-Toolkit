
#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
#include <ctime>
using namespace std;

const int MAX = 10;

void checkStrength()
{
    string pass;
    cout << "Enter password: ";
    cin >> pass;

    int upper = 0, lower = 0, digits = 0, symbols = 0;

    for (int i = 0; i < pass.length(); i++)
    {
        char c = pass[i];

        if (isupper(c))
            upper++;
        else if (islower(c))
            lower++;
        else if (isdigit(c))
            digits++;
        else
            symbols++;
    }

    int score = 0;

    if (pass.length() >= 8) score++;
    if (upper > 0) score++;
    if (lower > 0) score++;
    if (digits > 0) score++;
    if (symbols > 0) score++;

    cout << "Score: " << score << "/5 -> ";

    if (score <= 2)
        cout << "Weak" << endl;
    else if (score <= 4)
        cout << "Medium" << endl;
    else
        cout << "Strong" << endl;

    if (pass.length() < 8)
        cout << "- Use at least 8 characters" << endl;

    if (upper == 0)
        cout << "- Add an uppercase letter" << endl;

    if (lower == 0)
        cout << "- Add a lowercase letter" << endl;

    if (digits == 0)
        cout << "- Add a number" << endl;

    if (symbols == 0)
        cout << "- Add a symbol like @ or #" << endl;
}

void generatePassword()
{
    string chars = "abcdefghijklmnopqrstuvwxyz"
                   "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
                   "0123456789!@#$%&*";

    int length;

    cout << "Password length (8-20): ";
    cin >> length;

    while (length < 8 || length > 20)
    {
        cout << "Invalid. Try again: ";
        cin >> length;
    }

    string result = "";

    for (int i = 0; i < length; i++)
    {
        result += chars[rand() % chars.length()];
    }

    cout << "Your new password: " << result << endl;
}

string caesar(string text, int key)
{
    for (int i = 0; i < text.length(); i++)
    {
        char c = text[i];

        if (isupper(c))
            text[i] = (c - 'A' + key) % 26 + 'A';
        else if (islower(c))
            text[i] = (c - 'a' + key) % 26 + 'a';
    }

    return text;
}

void cipherMenu()
{
    string text;
    int key, choice;

    cout << "1) Encrypt   2) Decrypt: ";
    cin >> choice;

    cout << "Enter text (one word): ";
    cin >> text;

    cout << "Enter key (1-25): ";
    cin >> key;

    while (key < 1 || key > 25)
    {
        cout << "Invalid. Try again: ";
        cin >> key;
    }

    cout << "Result: "
         << caesar(text, choice == 1 ? key : 26 - key)
         << endl;
}

void addEntry(string sites[], string passes[], int& count)
{
    if (count == MAX)
    {
        cout << "Vault is full!" << endl;
        return;
    }

    string pass;

    cout << "Website name: ";
    cin >> sites[count];

    cout << "Password: ";
    cin >> pass;

    passes[count] = caesar(pass, 3);

    count++;

    cout << "Saved!" << endl;
}

void findEntry(string sites[], string passes[], int count)
{
    string name;

    cout << "Search website: ";
    cin >> name;

    for (int i = 0; i < count; i++)
    {
        if (sites[i] == name)
        {
            cout << "Password: "
                 << caesar(passes[i], 23) << endl;
            return;
        }
    }

    cout << "Not found." << endl;
}

int main()
{
    srand(static_cast<unsigned>(time(nullptr)));

    string sites[MAX];
    string passes[MAX];

    int count = 0;
    int choice;

    do
    {
        cout << "\n===== Password Toolkit =====" << endl;
        cout << "1. Check password strength" << endl;
        cout << "2. Generate password" << endl;
        cout << "3. Caesar cipher" << endl;
        cout << "4. Save password in vault" << endl;
        cout << "5. Find password in vault" << endl;
        cout << "0. Exit" << endl;

        cout << "Choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1: checkStrength(); break;
            case 2: generatePassword(); break;
            case 3: cipherMenu(); break;
            case 4: addEntry(sites, passes, count); break;
            case 5: findEntry(sites, passes, count); break;
            case 0: cout << "Goodbye!" << endl; break;
            default: cout << "Invalid choice!" << endl;
        }

    } while (choice != 0);

    return 0;
}
