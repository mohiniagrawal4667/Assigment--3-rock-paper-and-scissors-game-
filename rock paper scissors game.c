#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <locale.h>

#if defined(_WIN32)
#include <windows.h>
#endif

int GetComputerChoice();
int GetUserChoice();
int checkWinner(int userChoice, int computerChoice);
void printChoice(int choice, int isUser);

int main() {

    // Make program UTF-8 friendly (helps emojis)
    setlocale(LC_ALL, "");
#if defined(_WIN32)
    SetConsoleOutputCP(CP_UTF8);
#endif

    srand(time(NULL));

    int userScore = 0, compScore = 0;
    int userLives = 3;

    printf("\n********* ROCK ✊ PAPER 📄 SCISSORS ✂️ *********\n");
    printf("GAME MODE: Best of 3 | Lives: ❤️ ❤️ ❤️\n");

    for (int round = 1; round <= 3; round++) {
        printf("\n--------- ROUND %d ---------\n", round);

        int userChoice = GetUserChoice();
        int computerChoice = GetComputerChoice();

        printChoice(userChoice, 1);
        printChoice(computerChoice, 0);

        int result = checkWinner(userChoice, computerChoice);

        if (result == 1) {
            printf("🔥 You WIN this round!\n");
            userScore++;
        } 
        else if (result == -1) {
            printf("💀 You LOSE this round!\n");
            compScore++;
            userLives--;
        } 
        else {
            printf("😐 It's a TIE!\n");
        }

        printf("Lives left: ");
        for (int i = 0; i < userLives; i++) printf("❤️ ");
        printf("\n");

        if (userLives == 0) {
            printf("\nYou ran out of lives! 💔\n");
            break;
        }
    }

    printf("\n=========== FINAL SCORECARD ===========\n");
    printf("You: %d | Computer: %d\n", userScore, compScore);

    if (userScore > compScore)
        printf("🏆 FINAL RESULT: YOU WIN THE GAME!\n");
    else if (userScore < compScore)
        printf("😞 FINAL RESULT: YOU LOST THE GAME!\n");
    else
        printf("🤝 FINAL RESULT: MATCH TIED!\n");

    printf("========================================\n\n");

    return 0;
}


// Random computer choice
int GetComputerChoice() {
    return (rand() % 3) + 1;
}


// User input
int GetUserChoice() {
    int choice;

    do {
        printf("\nChoose an option:\n");
        printf("1. ROCK ✊ (ROCK)\n");
        printf("2. PAPER 📄 (PAPER)\n");
        printf("3. SCISSORS ✂️ (SCISSORS)\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
    } while (choice < 1 || choice > 3);

    return choice;
}


// Prints choice with emoji + text fallback
void printChoice(int choice, int isUser) {
    char *owner = isUser ? "You chose " : "Computer chose ";

    switch (choice) {
        case 1:
            printf("%sROCK ✊ (ROCK)\n", owner);
            break;
        case 2:
            printf("%sPAPER 📄 (PAPER)\n", owner);
            break;
        case 3:
            printf("%sSCISSORS ✂️ (SCISSORS)\n", owner);
            break;
    }
}


// Determine winner
// return: 1 = user wins, -1 = comp wins, 0 = tie
int checkWinner(int user, int comp) {
    if (user == comp) return 0;

    if ((user == 1 && comp == 3) ||
        (user == 2 && comp == 1) ||
        (user == 3 && comp == 2))
        return 1;

    return -1;
}
