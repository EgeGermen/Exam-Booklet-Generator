#include <stdio.h>      // Standard input/output library for file operations and printf/scanf
#include <stdlib.h>     // Standard library for memory allocation (malloc, calloc, free) and rand()
#include <string.h>     // String manipulation functions (strcpy, strlen, strcmp, etc.)
#include <time.h>       // Time library for seeding random number generator

// Define maximum number of questions that can be stored in the question bank
#define MAX_QUESTIONS 100

// Define maximum length for any text field (question body, options)
#define MAX_TEXT_LENGTH 500


//Ege Germen
//220201039
//CS-3005
//Project part 4


// Structure representing a single question
typedef struct {
    int number;                      // Question number from the source file
    char body[MAX_TEXT_LENGTH];      // The actual question text
    char optionA[MAX_TEXT_LENGTH];   // First answer option
    char optionB[MAX_TEXT_LENGTH];   // Second answer option
    char optionC[MAX_TEXT_LENGTH];   // Third answer option
    char optionD[MAX_TEXT_LENGTH];   // Fourth answer option
    char answer;                     // Correct answer ('A', 'B', 'C', or 'D')
} Question;

// Structure holding all questions (question bank)
typedef struct {
    Question questions[MAX_QUESTIONS]; // Array to store all questions
    int count;                         // Total number of questions loaded
} Question_Bank;

// Function prototypes - declaring functions before main() for C compiler
int load_questions(const char* filename, Question_Bank* bank);
void select_random_questions(const Question_Bank* bank, Question* selected, int n, int total);
void shuffle_questions(Question* questions, int n);
void shuffle_options(Question* q);
void write_booklet(const char* filename, const Question* questions, int n);
void write_answer_sheet(const char* filename, const Question* questions, int n);
void trim_newline(char* str);

int main() {
    // Seed the random number generator with current time to get different results each run
    srand(time(NULL));

    // Declare a question bank to hold all loaded questions
    Question_Bank bank;

    // 1. Load questions from file
    printf("Loading questions...\n");

    // Attempt to load questions from "sample.txt" file
    if (!load_questions("sample.txt", &bank)) {
        // If loading fails, display error and exit program
        printf("Error: Questions could not be loaded!\n");
        return 1;
    }

    // Display how many questions were successfully loaded
    printf("Total %d questions loaded.\n\n", bank.count);

    // 2. Get parameters from user
    int m, n;  // m = number of booklets, n = questions per booklet

    // Ask user how many different booklets to generate
    printf("How many booklets should be generated? ");
    scanf("%d", &m);

    // Ask user how many questions each booklet should contain
    printf("How many questions per booklet? (Max %d): ", bank.count);
    scanf("%d", &n);

    // Validation - ensure n doesn't exceed available questions
    if (n > bank.count) {
        printf("Error: Number of questions cannot exceed total questions in the bank!\n");
        return 1;
    }

    // Validation - ensure both values are positive
    if (m <= 0 || n <= 0) {
        printf("Error: Invalid values!\n");
        return 1;
    }

    printf("\n");

    // 3. Loop for each booklet - generate m different booklets
    for (int i = 0; i < m; i++) {
        // Array to hold selected questions for this booklet
        Question selected[MAX_QUESTIONS];

        // Select n random questions from the question bank
        select_random_questions(&bank, selected, n, bank.count);

        // Shuffle the order of selected questions to make each booklet unique
        shuffle_questions(selected, n);

        // Shuffle options (a, b, c, d) for each question to prevent pattern recognition
        for (int j = 0; j < n; j++) {
            shuffle_options(&selected[j]);
        }

        // Create output files - prepare filenames for booklet and answer key
        char booklet_name[50], answer_name[50];
        sprintf(booklet_name, "booklet_%d.txt", i + 1);  // e.g., "booklet_1.txt"
        sprintf(answer_name, "answer_%d.txt", i + 1);     // e.g., "answer_1.txt"

        // Write the booklet file containing questions
        write_booklet(booklet_name, selected, n);

        // Write the answer key file containing correct answers
        write_answer_sheet(answer_name, selected, n);

        // Inform user that this booklet was created successfully
        printf("Booklet %d created: %s and %s\n", i + 1, booklet_name, answer_name);
    }

    // All booklets generated successfully
    printf("\nAll booklets successfully created!\n");
    return 0;
}

// Loads questions from file into the question bank
// Returns 1 on success, 0 on failure
int load_questions(const char* filename, Question_Bank* bank) {
    // Attempt to open the file in read mode
    FILE* file = fopen(filename, "r");

    // Check if file opening was successful
    if (file == NULL) {
        printf("Error: Cannot open file %s!\n", filename);
        return 0;
    }

    // Buffer to hold each line read from file
    char line[MAX_TEXT_LENGTH];

    // Index to track current question being processed (-1 means no question yet)
    int question_index = -1;

    // Read file line by line until end of file
    while (fgets(line, sizeof(line), file)) {
        // Skip empty lines (lines with just newline or carriage return)
        if (line[0] == '\n' || line[0] == '\r') continue;

        // Check if this line starts a new question (begins with 'Q')
        if (line[0] == 'Q') {
            // Move to next question slot
            question_index++;

            // Find the colon separator in "Q1: Question text" format
            char* colon = strchr(line, ':');

            if (colon != NULL) {
                // Extract question number from format "Q1"
                sscanf(line, "Q%d", &bank->questions[question_index].number);

                // Copy question text (after colon and space) into body field
                strcpy(bank->questions[question_index].body, colon + 2);

                // Remove trailing newline characters from question text
                trim_newline(bank->questions[question_index].body);
            }
        }
        // Check if line is option A (starts with "a.")
        else if (line[0] == 'a' && line[1] == '.') {
            // Copy option text (skip "a. " prefix) into optionA field
            strcpy(bank->questions[question_index].optionA, line + 2);
            trim_newline(bank->questions[question_index].optionA);
        }
        // Check if line is option B (starts with "b.")
        else if (line[0] == 'b' && line[1] == '.') {
            // Copy option text (skip "b. " prefix) into optionB field
            strcpy(bank->questions[question_index].optionB, line + 2);
            trim_newline(bank->questions[question_index].optionB);
        }
        // Check if line is option C (starts with "c.")
        else if (line[0] == 'c' && line[1] == '.') {
            // Copy option text (skip "c. " prefix) into optionC field
            strcpy(bank->questions[question_index].optionC, line + 2);
            trim_newline(bank->questions[question_index].optionC);
        }
        // Check if line is option D (starts with "d.")
        else if (line[0] == 'd' && line[1] == '.') {
            // Copy option text (skip "d. " prefix) into optionD field
            strcpy(bank->questions[question_index].optionD, line + 2);
            trim_newline(bank->questions[question_index].optionD);
        }
        // Check if line contains the answer (starts with "ANS:")
        else if (strncmp(line, "ANS:", 4) == 0) {
            char ans_char;
            // Extract the answer character (a, b, c, or d)
            sscanf(line, "ANS: %c", &ans_char);
            // Convert lowercase to uppercase if needed ('a' -> 'A')
            if (ans_char >= 'a' && ans_char <= 'd') {
                bank->questions[question_index].answer = ans_char - 32;
            } else {
                bank->questions[question_index].answer = ans_char;
            }
        }
    }

    // Set total count of questions (question_index starts at 0, so add 1)
    bank->count = question_index + 1;

    // Close the file to free resources
    fclose(file);

    // Return success
    return 1;
}

// Selects n unique random questions from the question bank
// Ensures no question is selected twice
void select_random_questions(const Question_Bank* bank, Question* selected, int n, int total) {
    // Allocate memory for tracking which questions have been used
    // calloc initializes all values to 0 (false)
    int* used = (int*)calloc(total, sizeof(int));

    // Counter for how many questions have been selected so far
    int selected_count = 0;

    // Continue until we have selected n questions
    while (selected_count < n) {
        // Generate a random index between 0 and total-1
        int random_index = rand() % total;

        // Check if this question hasn't been used yet
        if (!used[random_index]) {
            // Copy this question to the selected array
            selected[selected_count] = bank->questions[random_index];

            // Mark this question as used
            used[random_index] = 1;

            // Increment the counter
            selected_count++;
        }
        // If question was already used, loop continues and tries another random index
    }

    // Free the dynamically allocated memory
    free(used);
}

// Shuffles questions using Fisher-Yates algorithm
// This randomly reorders the questions array
void shuffle_questions(Question* questions, int n) {
    // Iterate from last element down to second element
    for (int i = n - 1; i > 0; i--) {
        // Pick a random index from 0 to i (inclusive)
        int j = rand() % (i + 1);

        // Swap questions[i] and questions[j]
        Question temp = questions[i];
        questions[i] = questions[j];
        questions[j] = temp;
    }
}

// Shuffles options of a question and updates the correct answer accordingly
// This ensures the correct answer letter changes when options are shuffled
void shuffle_options(Question* q) {
    // Temporary array to hold all 4 options
    char temp_options[4][MAX_TEXT_LENGTH];

    // Copy current options to temporary array
    strcpy(temp_options[0], q->optionA);
    strcpy(temp_options[1], q->optionB);
    strcpy(temp_options[2], q->optionC);
    strcpy(temp_options[3], q->optionD);

    // Determine which index (0-3) is the correct answer
    // If answer is 'A', correct_index = 0; if 'B', then 1, etc.
    int correct_index = q->answer - 'A';

    // Fisher-Yates shuffle for the options array
    for (int i = 3; i > 0; i--) {
        // Pick random index from 0 to i
        int j = rand() % (i + 1);

        // Swap temp_options[i] and temp_options[j]
        char temp[MAX_TEXT_LENGTH];
        strcpy(temp, temp_options[i]);
        strcpy(temp_options[i], temp_options[j]);
        strcpy(temp_options[j], temp);

        // Track where the correct answer moved to
        // If the correct answer was at position i, it's now at position j
        if (correct_index == i) {
            correct_index = j;
        }
        // If the correct answer was at position j, it's now at position i
        else if (correct_index == j) {
            correct_index = i;
        }
    }

    // Write shuffled options back to the question structure
    strcpy(q->optionA, temp_options[0]);
    strcpy(q->optionB, temp_options[1]);
    strcpy(q->optionC, temp_options[2]);
    strcpy(q->optionD, temp_options[3]);

    // Update the correct answer letter based on new position
    // If correct_index is 0, answer becomes 'A'; if 1, becomes 'B', etc.
    q->answer = 'A' + correct_index;
}

// Creates booklet file containing all questions with their options
void write_booklet(const char* filename, const Question* questions, int n) {
    // Open file in write mode (creates new file or overwrites existing)
    FILE* file = fopen(filename, "w");

    // Check if file was opened successfully
    if (file == NULL) {
        printf("Error: Cannot create file %s!\n", filename);
        return;
    }

    // Write header for the booklet
    fprintf(file, "========================================\n");
    fprintf(file, "         EXAM BOOKLET\n");
    fprintf(file, "========================================\n\n");

    // Loop through all selected questions
    for (int i = 0; i < n; i++) {
        // Write question number and text
        fprintf(file, "Q%d: %s\n", i + 1, questions[i].body);

        // Write all four options
        fprintf(file, "a. %s\n", questions[i].optionA);
        fprintf(file, "b. %s\n", questions[i].optionB);
        fprintf(file, "c. %s\n", questions[i].optionC);
        fprintf(file, "d. %s\n", questions[i].optionD);

        // Add blank line between questions for readability
        fprintf(file, "\n");
    }

    // Close file to save changes
    fclose(file);
}

// Creates answer sheet file containing correct answers for all questions
void write_answer_sheet(const char* filename, const Question* questions, int n) {
    // Open file in write mode
    FILE* file = fopen(filename, "w");

    // Check if file was opened successfully
    if (file == NULL) {
        printf("Error: Cannot create file %s!\n", filename);
        return;
    }

    // Write header for answer key
    fprintf(file, "========================================\n");
    fprintf(file, "         ANSWER KEY\n");
    fprintf(file, "========================================\n\n");

    // Loop through all questions and write their correct answers
    for (int i = 0; i < n; i++) {
        // Write question number and corresponding correct answer letter
        fprintf(file, "Q%d: %c\n", i + 1, questions[i].answer);
    }

    // Write footer
    fprintf(file, "\n========================================\n");

    // Close file to save changes
    fclose(file);
}

// Removes newline and carriage return characters from end of string
// Also removes leading whitespace (spaces and tabs)
void trim_newline(char* str) {
    // Get length of the string
    size_t len = strlen(str);

    // Remove trailing newline and carriage return characters
    // Loop backwards from end of string
    while (len > 0 && (str[len - 1] == '\n' || str[len - 1] == '\r')) {
        // Replace newline with null terminator
        str[len - 1] = '\0';
        // Update length
        len--;
    }

    // Remove leading whitespace (spaces and tabs)
    int i = 0;
    // Find first non-whitespace character
    while (str[i] == ' ' || str[i] == '\t') {
        i++;
    }

    // If there was leading whitespace, shift the string left
    if (i > 0) {
        // memmove safely moves memory even when source and destination overlap
        // +1 to include null terminator in the move
        memmove(str, str + i, strlen(str + i) + 1);
    }
}