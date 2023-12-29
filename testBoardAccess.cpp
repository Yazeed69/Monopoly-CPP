#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>

// Function to edit a character in the string and reset the previous one
void editAndReset(std::string &currentBoard, const std::string &refBoard, int &prevIndex) {
    // Reset the previous character to its original state
    if (prevIndex != -1) {
        currentBoard[prevIndex] = refBoard[prevIndex];
    }

    // Random index, avoiding new line characters
    int index;
    do {
        index = rand() % currentBoard.length();
    } while (currentBoard[index] == '\n');

    // Replace the character at the random index with '@'
    currentBoard[index] = '@';
    prevIndex = index; // Save the current index
}

int main() {
    // Seed the random number generator
    srand(time(0));

    // Define the reference board
    std::string refBoard = 
    "       ....  ....................................  ....    \n"
    "        FP    KA  ??  IA  IA  BR  AA  VA  WW  MG    {}     \n"
    "   .... NA                                          PA ....\n"
    "   .... TA                                          NC ....\n"
    "   .... CC                                          CC ....\n"
    "   .... SP                   5 C                    PA ....\n"
    "   .... PR                   ? 4                    SL ....\n"
    "   .... VA                                          ?? ....\n"
    "   .... SA                                          PP ....\n"
    "   .... EC                                          LT ....\n"
    "   .... SP                                          BW ....\n"
    "        {}    CA  VA  ??  OA  RR  IT  BA  CC  MA    GO     \n"
    "       ....  ....................................  ....    \n";

    // Copy the reference board to the current board
    std::string currentBoard = refBoard;

    // Number of edits
    const double numEdits = 100; // Reduced to allow for visible printing
    int prevIndex = -1; // Track the previous edited index

    // Measure the average time to edit the string
    clock_t startTime = clock();
    for (int i = 0; i < numEdits; ++i) {
        editAndReset(currentBoard, refBoard, prevIndex);

        // Print the updated board
        std::cout << "Edit " << (i + 1) << ":\n" << currentBoard << std::endl;
    }
    clock_t endTime = clock();

    // Calculate the average edit time
    double avgEditTime = static_cast<double>(endTime - startTime) / CLOCKS_PER_SEC / numEdits;

    std::cout << "Average time per edit (including print): " << avgEditTime << " seconds" << std::endl;

    return 0;
}
