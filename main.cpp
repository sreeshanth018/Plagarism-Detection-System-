// #include <iostream>
// #include "file_utils.h"
// #include "comparator.h"
// using namespace std;

// int main()
// {
//     string f1 = readFile("text1.txt");
//     string f2 = readFile("text2.txt");

//     f1 = normalize(f1);
//     f2 = normalize(f2);

//     double score = similarity(f1,f2);

//     cout << "Similarity = " << score << "%\n";

//     if(score > 70)
//         cout << "PLAGIARISM DETECTED\n";
//     else
//         cout << "No plagiarism\n";
// }

// #include <iostream>
// #include "file_utils.h"
// #include "comparator.h"

// using namespace std;

// int main()
// {
//     // Read files
//     string f1 = readFile("text1.txt");
//     string f2 = readFile("text2.txt");

//     // Normalize
//     f1 = normalize(f1);
//     f2 = normalize(f2);

//     // Debug: check if files were read correctly
//     cout << "Text1 size: " << f1.size() << endl;
//     cout << "Text2 size: " << f2.size() << endl;

//     // Calculate similarity
//     double score = similarity(f1, f2);

//     cout << "Similarity = " << score << "%\n";

//     if(score > 70)
//         cout << "PLAGIARISM DETECTED\n";
//     else
//         cout << "No plagiarism\n";

//     return 0;
// }


#include <iostream>
#include <vector>
#include "file_utils.h"
#include "threaded_comparator.h"

using namespace std;

int main()
{
    vector<string> fileContents;
    vector<string> fileNames;

    while(true)
    {
        cout << "\nEnter filename (or 'exit'): ";
        string filename;
        cin >> filename;

        if(filename == "exit")
            break;

        string content = readFile(filename);
        content = normalize(content);

        if(content.empty())
        {
            cout << "Could not read file.\n";
            continue;
        }

        cout << "\nChecking plagiarism...\n";

        compareWithAll(
            content,
            filename,
            fileContents,
            fileNames
        );

        fileContents.push_back(content);
        fileNames.push_back(filename);

        cout << "File stored in system.\n";
    }
}
