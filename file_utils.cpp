#include "file_utils.h"
#include <fstream>
#include <sstream>
#include <cctype>
using namespace std;

string readFile(const string& filename)
{
    ifstream file(filename);
    stringstream buffer;
    buffer << file.rdbuf();
    return buffer.str();
}

string normalize(const string& text)
{
    string result;
    for(char c : text)
    {
        if(isalnum(c) || c==' ')
            result += tolower(c);
    }
    return result;
}
