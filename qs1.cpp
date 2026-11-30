#include <iostream>
#include <string>
using namespace std;

int main() {
    string sentence, word;

    cout << "Enter a string: ";
    getline(cin, sentence);

    while(true) {
        cout << "Enter a word to search in string: ";
        cin >> word;

        bool found = false;

        for(int a = 0; a <= sentence.length() - word.length(); a++) 
		{
            int b = 0;

            while(b < word.length() && sentence[a + b] == word[b]) 
			{
                b++;
            }

            if(b == word.length()) 
			{
                found = true;
                break;
            }
        }

        if(found)
            cout << word << " Word found!" << endl;
        else
            cout << word << " Word not found!" << endl;

        break;
    }
    return 0;
}
