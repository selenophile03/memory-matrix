#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
    #include <windows.h>
    #define CLEAR_SCREEN() system("cls")
    #define SLEEP_MS(ms) Sleep(ms)
#else
    #include <unistd.h>
    #define CLEAR_SCREEN() system("clear")
    #define SLEEP_MS(ms) usleep((ms) * 1000)
#endif

#define MAX_LEVELS 50

void display_menu() {
    CLEAR_SCREEN();
    printf("==========================================\n");
    printf("     WELCOME TO MEMORY MATRIX: RESONANCE  \n");
    printf("==========================================\n");
    printf("Instructions:\n");
    printf("1. Watch the sequence of numbers flash on screen.\n");
    printf("2. Memorise them before they vanish!\n");
    printf("3. Type the sequence back, pressing Enter after each digit.\n\n");
    printf("Press [Enter] to begin your training...");
    getchar();
}

int main() {
    int sequence[MAX_LEVELS];
    int player_input[MAX_LEVELS];
    int level = 1;
    int game_over = 0;

    srand(time(NULL));
    display_menu();

    while (level <= MAX_LEVELS && !game_over) {
        CLEAR_SCREEN();
        printf("--- LEVEL %d ---\n", level);
        printf("Prepare your mind...\n\n");
        SLEEP_MS(1200);

        sequence[level - 1] = (rand() % 9) + 1;

        printf("SEQUENCE: ");
        for (int i = 0; i < level; i++) {
            printf("%d ", sequence[i]);
        }
        printf("\n");
        fflush(stdout);

        SLEEP_MS(1000 + (level * 200));
        CLEAR_SCREEN();

        printf("--- LEVEL %d: YOUR TURN ---\n", level);
        printf("Type the digits one by one:\n");

        for (int i = 0; i < level; i++) {
            printf("Digit #%d: ", i + 1);
            
            if (scanf("%d", &player_input[i]) != 1) {
                // Clear invalid character input buffer to avoid infinite loops
                while (getchar() != '\n'); 
                game_over = 1;
                break;
            }

            if (player_input[i] != sequence[i]) {
                game_over = 1;
                break;
            }
        }

        if (!game_over) {
            printf("\n✨ Correct! Progressing to next layer...\n");
            level++;
            SLEEP_MS(1500);
        }
    }

    CLEAR_SCREEN();
    if (game_over) {
        printf("❌ GAME OVER! Memory connection severed.\n");
        printf("You lost at level %d.\n", level);
        printf("\nThe correct sequence was: ");
        for(int i = 0; i < level; i++) {
            printf("%d ", sequence[i]);
        }
        printf("\n");
    } else {
        printf("🏆 CONGRATULATIONS! You beat all %d levels!\n", MAX_LEVELS);
    }
    
    printf("\nThank you for playing.\n");
    return 0;
}
