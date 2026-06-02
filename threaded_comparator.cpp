#include "threaded_comparator.h"
#include "comparator.h"
#include <thread>
#include <mutex>
#include <iostream>
#include <vector>

using namespace std;

mutex outputMutex;

void worker(
    const string& newFile,
    const string& oldFile,
    const string& newName,
    const string& oldName
)
{
    double score = similarity(newFile, oldFile);

    lock_guard<mutex> lock(outputMutex);
    cout << newName << " vs " << oldName
         << " -> " << score << "%";

    if(score > 70)
        cout << "  [PLAGIARISM]\n";
    else
        cout << "  [OK]\n";
}

void compareWithAll(
    const string& newFile,
    const string& newName,
    const vector<string>& oldFiles,
    const vector<string>& oldNames
)
{
    vector<thread> threads;

    for(size_t i = 0; i < oldFiles.size(); i++)
    {
        threads.emplace_back(
            worker,
            cref(newFile),
            cref(oldFiles[i]),
            cref(newName),
            cref(oldNames[i])
        );
    }

    for(auto& t : threads)
        t.join();
}
