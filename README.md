# 📝 Plagiarism Detection System

A high-performance, multi-threaded C++ application that detects plagiarism between text documents using the **Longest Common Subsequence (LCS)** algorithm. Submit files interactively and the system compares each new submission against all previously loaded documents in parallel.

---

## ✨ Features

- **LCS-Based Similarity Scoring** — Uses the classic dynamic-programming LCS algorithm to compute an accurate similarity percentage between two texts.
- **Interactive CLI** — Continuously accepts filenames via the terminal; each new file is compared against every previously submitted file before being stored.
- **Multi-Threaded Comparison** — Spawns one thread per comparison, enabling concurrent evaluation against the entire document pool.
- **Thread-Safe Output** — Uses `std::mutex` to ensure clean, interleaved-free console output across threads.
- **Text Normalization** — Lowercases text, strips punctuation and special characters, and retains only alphanumeric characters and spaces for fair comparison.
- **Configurable Threshold** — Default plagiarism threshold is **70 %**; easily adjustable in source.

---

## 📂 Project Structure

```
plagiarism_project/
├── main.cpp                   # Interactive CLI entry point
├── comparator.cpp / .h        # Similarity scoring (LCS length ÷ max string length)
├── lcs.cpp / .h               # LCS dynamic-programming implementation
├── file_utils.cpp / .h        # File I/O (readFile) and text normalization
├── threaded_comparator.cpp / .h  # Multi-threaded comparison engine
├── text1.txt                  # Sample test document
├── text2.txt                  # Sample test document
├── text3.txt                  # Sample test document
└── README.md
```

---

## 🚀 Getting Started

### Prerequisites

| Requirement | Notes |
|---|---|
| **C++11** (or later) compiler | GCC, Clang, or MSVC |
| **POSIX threads / C++ threads** | Required for `std::thread` / `std::mutex` |

### Build

#### Using g++ (Linux / macOS / MinGW)

```bash
g++ -std=c++11 -O2 -o plagiarism main.cpp comparator.cpp lcs.cpp file_utils.cpp threaded_comparator.cpp -pthread
```

#### Using MSVC (Windows — Developer Command Prompt)

```bash
cl /EHsc /O2 main.cpp comparator.cpp lcs.cpp file_utils.cpp threaded_comparator.cpp /Fe:plagiarism.exe
```

### Run

```bash
./plagiarism        # Linux / macOS
plagiarism.exe      # Windows
```

---

## 💻 Usage

The application launches an **interactive loop**. Enter filenames one at a time — each file is normalized, compared against all previously stored files, and then added to the pool.

```
Enter filename (or 'exit'): text1.txt

Checking plagiarism...
File stored in system.

Enter filename (or 'exit'): text2.txt

Checking plagiarism...
text2.txt vs text1.txt -> 72.3%  [PLAGIARISM]
File stored in system.

Enter filename (or 'exit'): text3.txt

Checking plagiarism...
text3.txt vs text1.txt -> 35.1%  [OK]
text3.txt vs text2.txt -> 58.7%  [OK]
File stored in system.

Enter filename (or 'exit'): exit
```

> **Tip:** Place your `.txt` files in the same directory as the executable, or provide a relative / absolute path.

---

## 🔬 Algorithm Details

### Longest Common Subsequence (LCS)

The LCS algorithm builds an `(m+1) × (n+1)` DP table to find the longest sequence of characters appearing in the same relative order in both strings.

### Similarity Formula

```
Similarity (%) = ( LCS Length / max(|A|, |B|) ) × 100
```

where `|A|` and `|B|` are the lengths of the two normalized strings.

### Text Normalization Pipeline

| Step | Description |
|---|---|
| Lowercase | All characters converted via `tolower()` |
| Strip non-alphanumeric | Only `[a-z0-9 ]` characters are retained |
| Preserve spaces | Single spaces between words are kept for semantic separation |

---

## ⚡ Performance

| Metric | Complexity |
|---|---|
| **Time** | O(m × n) per pair — DP table fill |
| **Space** | O(m × n) per pair — full DP matrix |
| **Threading** | One `std::thread` per file-pair; scales with available CPU cores |

> For very large documents, consider a space-optimized LCS variant (two-row DP) to reduce memory from O(m × n) to O(min(m, n)).

---

## ⚙️ Configuration

### Adjusting the Plagiarism Threshold

Edit the threshold in `threaded_comparator.cpp`:

```cpp
if(score > 70)    // ← Change 70 to your desired threshold
    cout << "  [PLAGIARISM]\n";
```

### Recommended Thresholds

| Range | Interpretation |
|---|---|
| **90 %+** | Near-identical or directly copied text |
| **70 – 90 %** | Significant overlap — likely plagiarism |
| **50 – 70 %** | Moderate similarity — may warrant review |
| **< 50 %** | Likely original work |

---

## 🧩 Using as a Library

You can integrate the core modules into your own project:

```cpp
#include "file_utils.h"
#include "comparator.h"

std::string text1 = normalize(readFile("essay_a.txt"));
std::string text2 = normalize(readFile("essay_b.txt"));

double score = similarity(text1, text2);   // e.g., 82.5
```

For batch comparison:

```cpp
#include "threaded_comparator.h"

std::vector<std::string> corpus      = { /* normalized texts */ };
std::vector<std::string> corpusNames = { /* filenames */ };

compareWithAll(newText, "submission.txt", corpus, corpusNames);
```

---

## 🛣️ Future Enhancements

- [ ] Support for additional file formats (PDF, DOCX)
- [ ] Web-based UI for drag-and-drop comparison
- [ ] Database integration for persistent comparison history
- [ ] Space-optimized LCS (two-row DP)
- [ ] Semantic / NLP-based similarity analysis
- [ ] Integration with academic integrity platforms

---
