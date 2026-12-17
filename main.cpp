
#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <fstream>
#include <sstream>
using namespace std;
vector<vector<string>> undoStack;
int main()
{

    vector<string> lines;
    int choice;

    do
    {
        cout << "\n===== MY TEXT EDITOR =====\n";
        cout << "1. Insert a line\n";
        cout << "2. Display document\n";
        cout << "3. Remove a line\n";
        cout << "4. Save document\n";
        cout << "5. Load document\n";
        cout << "6. Search\n";
        cout << "7. Find and Replace\n";
        cout << "8. Line Count / Word Count\n";
        cout << "0. Exit\n";

        cout << "Enter your choice: ";
        cin >> choice;

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        switch (choice)
        {

        case 1:
        {
            string text;

            cout << "Enter your line: ";
            getline(cin, text);
            undoStack.push_back(lines);
            lines.push_back(text);

            cout << "Line inserted successfully!\n";
            break;
        }

        case 2:
        {
            if (lines.empty())
            {
                cout << "Document is empty!\n";
            }
            else
            {
                cout << "\n===== DOCUMENT =====\n";

                for (int i = 0; i < lines.size(); i++)
                {
                    cout << i + 1 << ". " << lines[i] << endl;
                }
            }
            break;
        }
        case 3:
        {
            int lineNumber;

            if (lines.empty())
            {
                cout << "Document is empty!\n";
            }
            else
            {
                cout << "Enter line number to delete: ";
                cin >> lineNumber;

                if (lineNumber < 1 || lineNumber > lines.size())
                {
                    cout << "Invalid line number!\n";
                }
                else
                {
                    undoStack.push_back(lines);
                    lines.erase(lines.begin() + lineNumber - 1);

                    cout << "Line deleted successfully!\n";
                }
            }

            break;
        }
        case 4:
        {
            ofstream file("document.txt");

            if (!file)
            {
                cout << "Unable to open file!\n";
                break;
            }

            for (int i = 0; i < lines.size(); i++)
            {
                file << lines[i] << endl;
            }

            file.close();

            cout << "Document saved successfully!\n";
            break;
        }
        case 5:
        {
            ifstream file("document.txt");

            if (!file)
            {
                cout << "File not found!\n";
                break;
            }

            lines.clear();

            string text;

            while (getline(file, text))
            {
                lines.push_back(text);
            }

            file.close();

            cout << "Document loaded successfully!\n";
            break;
        }

        case 6:
        {
            string word;
            bool found = false;

            cout << "Enter word or phrase to search: ";
            getline(cin, word);

            for (int i = 0; i < lines.size(); i++)
            {

                if (lines[i].find(word) != string::npos)
                {

                    cout << "Found at line " << i + 1 << endl;

                    found = true;
                }
            }

            if (!found)
            {
                cout << "Word not found in the document!\n";
            }

            break;
        }

        case 7:
        {
            string oldWord, newWord;
            int mode;

            cout << "1. Replace on a particular line\n";
            cout << "2. Replace throughout the document\n";
            cout << "Enter your choice: ";
            cin >> mode;

            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            cout << "Enter word or phrase to find: ";
            getline(cin, oldWord);

            cout << "Enter replacement: ";
            getline(cin, newWord);

            if (oldWord.empty())
            {
                cout << "Search text cannot be empty!\n";
                break;
            }

            int count = 0;

            if (mode == 1)
            {
                int lineNumber;

                cout << "Enter line number: ";
                cin >> lineNumber;

                if (lineNumber < 1 || lineNumber > lines.size())
                {
                    cout << "Invalid line number!\n";
                    break;
                }

                size_t pos = 0;

                while ((pos = lines[lineNumber - 1].find(oldWord, pos)) != string::npos)
                {

                    lines[lineNumber - 1].replace(pos, oldWord.length(), newWord);

                    pos += newWord.length();
                    count++;
                }
            }

            else if (mode == 2)
            {

                for (int i = 0; i < lines.size(); i++)
                {

                    size_t pos = 0;

                    while ((pos = lines[i].find(oldWord, pos)) != string::npos)
                    {

                        lines[i].replace(pos, oldWord.length(), newWord);

                        pos += newWord.length();
                        count++;
                    }
                }
            }

            else
            {
                cout << "Invalid choice!\n";
                break;
            }

            cout << "Total replacements: " << count << endl;

            break;
        }

        case 8:
        {
            int totalLines = lines.size();
            int totalWords = 0;

            for (int i = 0; i < lines.size(); i++)
            {

                stringstream ss(lines[i]);
                string word;

                while (ss >> word)
                {
                    totalWords++;
                }
            }

            cout << "Total Lines: " << totalLines << endl;
            cout << "Total Words: " << totalWords << endl;

            break;
        }

        case 0:
            cout << "Exiting Text Editor...\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    return 0;
}
