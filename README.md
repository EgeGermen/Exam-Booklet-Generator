# Exam Booklet Generator (CS3005 Project Part 4)

This project is a C-based automated exam generator designed to create unique exam booklets from a question bank. It randomizes both the selection and order of questions, as well as the order of multiple-choice options, ensuring that every generated booklet is distinct.

## Author
- **Name:** Ege Germen
- **Student ID:** 220201039

## Key Features
- **Question Banking:** Loads a large set of questions from a structured text file (`sample.txt`).
- **Randomization:** 
    - Randomly selects a subset of questions from the bank.
    - Shuffles the order of selected questions.
    - Shuffles the options (A, B, C, D) for each question.
- **Dynamic Answer Keys:** Automatically generates a matching answer key for each booklet, accounting for the shuffled options.
- **Configurable:** Allows the user to specify the number of booklets and the number of questions per booklet.
- **Robust Parsing:** Handles leading/trailing whitespace and various line endings in the input file.

## Project Structure
- `main.c`: The core logic of the application, including file I/O, randomization algorithms (Fisher-Yates shuffle), and output generation.
- `CMakeLists.txt`: Configuration for building the project using CMake.
- `sample.txt`: A sample input file containing multiple-choice questions about Java programming.

## Input File Format (`sample.txt`)
The input file should follow this specific structure for each question:
```text
Q1: Question text goes here...
a. Option A text
b. Option B text
c. Option C text
d. Option D text
ANS: d. 
```
*Note: The parser is flexible with whitespace, but the `Q`, `a.`, `b.`, `c.`, `d.`, and `ANS:` prefixes are essential.*

## Getting Started

### Prerequisites
- A C compiler (e.g., GCC, Clang, or MSVC)
- CMake (version 4.0 or higher)

### Building the Project
1. Open a terminal in the project directory.
2. Create a build directory and run CMake:
   ```bash
   mkdir build
   cd build
   cmake ..
   cmake --build .
   ```

### Running the Program
1. Ensure `sample.txt` is in the same directory as the executable.
2. Run the generated executable:
   ```bash
   ./CS3005_Project3
   ```
3. Follow the on-screen prompts:
   - Enter the number of booklets to generate.
   - Enter the number of questions per booklet.

## Output
The program will generate two files for each booklet:
- `booklet_n.txt`: Contains the randomized exam questions.
- `answer_n.txt`: Contains the corresponding answer key.

## Implementation Details
- **Fisher-Yates Shuffle:** Used for unbiased shuffling of both questions and options.
- **Memory Management:** Uses dynamic memory for tracking used questions during selection.
- **Struct-based Design:** Organizes data using `Question` and `Question_Bank` structures for clean and maintainable code.
