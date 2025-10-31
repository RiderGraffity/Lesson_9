#include <iostream>
#include <string>
using namespace std;

string compressText(const string& s) {
    string result;
    bool inWord = false;
    bool firstSpace = true;

    for (char c : s) {
        if (c == ' ') {
            if (inWord) {
                firstSpace = false;
            }
            if (!firstSpace) {
                result += ' ';
                firstSpace = true;
            }
            inWord = false;
        }
        else {
            result += c;
            inWord = true;
            firstSpace = false;
        }
    }

    if (!result.empty() && result.back() == ' ') {
        result.pop_back();
    }

    return result;
}

string removeComments(const string& code) {
    string result;
    bool inBlockComment = false;
    bool inLineComment = false;

    for (size_t i = 0; i < code.size(); i++) {
        if (!inBlockComment && !inLineComment) {
            if (i + 1 < code.size() && code[i] == '/' && code[i + 1] == '/') {
                inLineComment = true;
                i++;
                continue;
            }
            else if (i + 1 < code.size() && code[i] == '/' && code[i + 1] == '*') {
                inBlockComment = true;
                i++;
                continue;
            }
        }

        if (inLineComment) {
            if (code[i] == '\n') {
                inLineComment = false;
                result += '\n';
            }
            continue;
        }

        if (inBlockComment) {
            if (i + 1 < code.size() && code[i] == '*' && code[i + 1] == '/') {
                inBlockComment = false;
                i++;
            }
            continue;
        }

        result += code[i];
    }

    return result;
}

string highlight(const string& text, const string& pattern) {
    if (pattern.empty()) return text;

    string result;
    size_t pos = 0;
    size_t found;

    while ((found = text.find(pattern, pos)) != string::npos) {
        result += text.substr(pos, found - pos);
        result += "(" + pattern + ")";
        pos = found + pattern.length();
    }

    result += text.substr(pos);

    return result;
}

void parsePath(const string& path) {
    string modifiedPath = path;

    for (char& c : modifiedPath) {
        if (c == '\\') c = '/';
    }

    size_t lastSlash = modifiedPath.find_last_of('/');
    string pathWithoutFile = (lastSlash == string::npos) ? "" : modifiedPath.substr(0, lastSlash);

    string lastFolder = "";
    if (lastSlash != string::npos) {
        size_t prevSlash = modifiedPath.find_last_of('/', lastSlash - 1);
        if (prevSlash != string::npos) {
            lastFolder = modifiedPath.substr(prevSlash + 1, lastSlash - prevSlash - 1);
        }
        else if (lastSlash > 0) {
            lastFolder = modifiedPath.substr(0, lastSlash);
        }
    }
    string filenameWithExt = (lastSlash == string::npos) ? modifiedPath : modifiedPath.substr(lastSlash + 1);

    size_t lastDot = filenameWithExt.find_last_of('.');
    string extension = (lastDot == string::npos || lastDot == 0) ? "" : filenameWithExt.substr(lastDot);

    string filenameOnly = filenameWithExt;
    if (lastDot != string::npos && lastDot != 0) {
        filenameOnly = filenameWithExt.substr(0, lastDot);
    }

    cout << "a) \"" << pathWithoutFile << "\"" << endl;
    cout << "b) \"" << lastFolder << "\"" << endl;
    cout << "c) \"" << filenameWithExt << "\"" << endl;
    cout << "d) \"" << extension << "\"" << endl;
    cout << "e) \"" << filenameOnly << "\"" << endl;
}

int main() {
    while (true) {
        int choice = 0;
        cout << "Enter your choice (1,2,3,6; 0 - exit): ";
        cin >> choice;
        cin.ignore();

        if (choice == 1) {
            system("cls");
            cout << "Enter text: ";
            string s;
            getline(cin, s);
            cout << "Compressed text: [" << compressText(s) << "]" << endl;
            cin.ignore();
            system("cls");
        }
        else if (choice == 2) {
            system("cls");
            cout << "Enter code (finish with empty line):\n";
            string s1, code;
            while (getline(cin, s1) && !s1.empty()) {
                code += s1 + "\n";
            }
            cout << "Code without comments:\n" << removeComments(code) << endl;
            cin.ignore();
            system("cls");
        }
        else if (choice == 3) {
            system("cls");
            cout << "Enter text: ";
            string text;
            getline(cin, text);
            cout << "Enter pattern to highlight: ";
            string pattern;
            getline(cin, pattern);
            cout << "Result: " << highlight(text, pattern) << endl;
            cin.ignore();
            system("cls");
        }   
        else if (choice == 6) {
            system("cls");
            cout << "Enter file path: ";
            string path;
            getline(cin, path);
            parsePath(path);
            cin.ignore();
            system("cls");
        }
        else if (choice == 0) {
            system("cls");
            cout << "Goodbye!" << endl;
            break;
            cin.ignore();
            system("cls");
        }
        else {
            cout << "Invalid choice! Please try again." << endl;
        }
        cout << "------------------------" << endl;
    }

    return 0;
}