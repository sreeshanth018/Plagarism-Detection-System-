#ifndef THREADED_COMPARATOR_H
#define THREADED_COMPARATOR_H

#include <string>
#include <vector>

void compareWithAll(
    const std::string& newFile,
    const std::string& newName,
    const std::vector<std::string>& oldFiles,
    const std::vector<std::string>& oldNames
);

#endif
