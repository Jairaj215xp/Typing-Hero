#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 300
#define MAX_NAME 50
#define MAX_SCORES 100

// Global session stats
int total_tests = 0;
double total_accuracy = 0.0;
double best_wpm = 0.0;

void clear_screen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void show_banner(const char *username) {
    clear_screen();
    printf("=====================================================\n");
    printf("                 TYPING HERO: CONSOLE                \n");
    printf("=====================================================\n");
    if (username && username[0] != '\0') {
        printf(" Player: %s\n", username);
    }
    printf("-----------------------------------------------------\n");
}

void update_session_stats(double accuracy, double wpm) {
    total_tests++;
    total_accuracy += accuracy;
    if (wpm > best_wpm) best_wpm = wpm;
}

void save_user_result(const char *username, double accuracy, double wpm, double time_taken) {
    char fname[100];
    FILE *fp;

    // Per-user stats file
    sprintf(fname, "%s_stats.txt", username);
    fp = fopen(fname, "a");
    if (fp != NULL) {
        fprintf(fp, "WPM: %.2f  Accuracy: %.2f%%  Time: %.2f sec\n",
                wpm, accuracy, time_taken);
        fclose(fp);
    }

    // Global highscores file
    fp = fopen("highscores.txt", "a");
    if (fp != NULL) {
        fprintf(fp, "%s %.2f\n", username, wpm);
        fclose(fp);
    }
}

const char *get_rank_from_xp(int xp) {
    if (xp < 50)         return "Beginner Typist";
    else if (xp < 100)   return "Fast Learner";
    else if (xp < 200)   return "Keyboard Ninja";
    else                 return "Typing Legend";
}

void show_session_summary() {
    printf("\n================ SESSION SUMMARY ================\n");
    if (total_tests == 0) {
        printf("No tests taken in this session yet.\n");
    } else {
        printf("Tests taken   : %d\n", total_tests);
        printf("Best WPM      : %.2f\n", best_wpm);
        printf("Avg Accuracy  : %.2f %%\n", total_accuracy / total_tests);
    }
    printf("================================================\n");
}

// Highscore structure
typedef struct {
    char name[MAX_NAME];
    double wpm;
} Highscore;

void show_highscores() {
    FILE *fp = fopen("highscores.txt", "r");
    if (!fp) {
        printf("\nNo highscores recorded yet.\n");
        return;
    }

    Highscore scores[MAX_SCORES];
    int count = 0;

    while (count < MAX_SCORES &&
           fscanf(fp, "%s %lf", scores[count].name, &scores[count].wpm) == 2) {
        count++;
    }
    fclose(fp);

    if (count == 0) {
        printf("\nNo highscores recorded yet.\n");
        return;
    }

    // Simple bubble sort (descending by WPM)
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - i - 1; j++) {
            if (scores[j].wpm < scores[j + 1].wpm) {
                Highscore temp = scores[j];
                scores[j] = scores[j + 1];
                scores[j + 1] = temp;
            }
        }
    }

    printf("\n================ HIGH SCORES =================\n");
    int limit = count < 10 ? count : 10;
    for (int i = 0; i < limit; i++) {
        printf("%2d. %-15s  %.2f WPM\n", i + 1, scores[i].name, scores[i].wpm);
    }
    printf("==============================================\n");
}

int choose_difficulty() {
    int level;
    printf("\nChoose difficulty:\n");
    printf("1. Easy\n");
    printf("2. Medium\n");
    printf("3. Hard\n");
    printf("Enter choice: ");
    scanf("%d", &level);
    while (getchar() != '\n');  // clear buffer

    if (level < 1 || level > 3) {
        printf("Invalid choice, defaulting to Easy.\n");
        level = 1;
    }
    return level;
}

const char *get_random_sentence(int level) {
    static const char *easy[] = {
        "hello world",
        "practice typing daily",
        "typing is fun",
        "i love coding",
        "keep improving"
    };
    static const char *medium[] = {
        "Typing speed is very important in programming.",
        "Practice makes a man perfect in every skill.",
        "Accuracy matters more than speed at the beginning.",
        "Consistent practice boosts your confidence.",
        "Always try to learn something new every day."
    };
    static const char *hard[] = {
        "C-language: fast, powerful & close to hardware!",
        "Debugging code requires patience, focus, and logic.",
        "Professional coders write clean, readable programs.",
        "Gamified learning makes practice much more engaging.",
        "Optimize performance without sacrificing readability."
    };

    int index;
    switch (level) {
        case 1: {
            int n = sizeof(easy) / sizeof(easy[0]);
            index = rand() % n;
            return easy[index];
        }
        case 2: {
            int n = sizeof(medium) / sizeof(medium[0]);
            index = rand() % n;
            return medium[index];
        }
        case 3: {
            int n = sizeof(hard) / sizeof(hard[0]);
            index = rand() % n;
            return hard[index];
        }
        default:
            return "Something went wrong with difficulty selection.";
    }
}

void evaluate_and_show(const char *target, const char *typed,
                       double time_taken, const char *username) {
    int total_chars = (int)strlen(target);
    int correct_chars = 0;
    int errors = 0;
    int combo = 0;
    int max_combo = 0;

    char error_line[MAX_LEN];
    int i;

    for (i = 0; i < total_chars && i < MAX_LEN - 1; i++) {
        if (typed[i] == '\0') {
            errors++;
            combo = 0;
            error_line[i] = '^';
        } else if (typed[i] == target[i]) {
            correct_chars++;
            combo++;
            if (combo > max_combo) max_combo = combo;
            error_line[i] = ' ';
        } else {
            errors++;
            combo = 0;
            error_line[i] = '^';
        }
    }
    error_line[i] = '\0';

    // Count extra characters (beyond target length) as errors
    int extra = 0;
    while (typed[i] != '\0') {
        extra++;
        i++;
    }
    errors += extra;

    // Accuracy
    double accuracy = 0.0;
    if (total_chars > 0) {
        accuracy = (correct_chars * 100.0) / total_chars;
    }

    // WPM
    double wpm = 0.0;
    if (time_taken > 0) {
        double time_in_minutes = time_taken / 60.0;
        double words_typed = correct_chars / 5.0;
        wpm = words_typed / time_in_minutes;
    }

    // XP & Rank
    int xp = (int)(wpm * accuracy / 10.0);
    const char *rank = get_rank_from_xp(xp);

    // Show detailed results
    printf("\n================= MISSION REPORT =================\n");
    printf("Original   : %s\n", target);
    printf("You typed  : %s\n", typed);
    printf("Mistakes   : %s\n", error_line);
    if (extra > 0) {
        printf("Note       : You typed %d extra character(s).\n", extra);
    }
    printf("--------------------------------------------------\n");
    printf("Time taken : %.2f seconds\n", time_taken);
    printf("Total chars (target) : %d\n", total_chars);
    printf("Correct chars        : %d\n", correct_chars);
    printf("Errors (incl. extra) : %d\n", errors);
    printf("Highest combo        : %d\n", max_combo);
    printf("Accuracy             : %.2f %%\n", accuracy);
    printf("Speed                : %.2f WPM\n", wpm);
    printf("XP earned            : %d\n", xp);
    printf("Rank                 : %s\n", rank);
    printf("==================================================\n");

    // Motivational message
    if (wpm < 20) {
        printf("Tip: Keep practicing! Focus on accuracy first.\n");
    } else if (wpm < 40) {
        printf("Nice! You're getting faster. Maintain accuracy.\n");
    } else {
        printf("Wow! You type like a pro! Keep it up.\n");
    }

    // Update session + save to files
    update_session_stats(accuracy, wpm);
    save_user_result(username, accuracy, wpm, time_taken);
}

void start_typing_test(const char *username) {
    int level = choose_difficulty();
    const char *sentence = get_random_sentence(level);
    char typed[MAX_LEN];

    show_banner(username);
    printf("MISSION: Type the following line as accurately as you can.\n");
    printf("\n>>> %s\n", sentence);
    printf("-----------------------------------------------------\n");
    printf("Press ENTER when you are ready to start...");
    getchar();  // wait for ENTER

    printf("\nStart typing below and press ENTER when done:\n");

    time_t start_time = time(NULL);
    if (!fgets(typed, MAX_LEN, stdin)) {
        printf("Input error.\n");
        return;
    }
    time_t end_time = time(NULL);

    // Remove newline
    size_t len = strlen(typed);
    if (len > 0 && typed[len - 1] == '\n') {
        typed[len - 1] = '\0';
    }

    double time_taken = difftime(end_time, start_time);

    evaluate_and_show(sentence, typed, time_taken, username);
}

int main() {
    char username[MAX_NAME];
    int choice;

    srand((unsigned int)time(NULL));

    clear_screen();
    printf("=====================================================\n");
    printf("                 WELCOME TO TYPING HERO              \n");
    printf("=====================================================\n");
    printf("Enter your name: ");
    if (scanf("%49s", username) != 1) {
        printf("Error reading name. Exiting.\n");
        return 1;
    }
    while (getchar() != '\n');  // clear buffer

    do {
        show_banner(username);
        printf("Main Menu:\n");
        printf("1. Start Typing Mission\n");
        printf("2. View High Scores\n");
        printf("3. View Session Summary\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        if (scanf("%d", &choice) != 1) {
            // Invalid input handling
            while (getchar() != '\n');
            choice = 0;
        }
        while (getchar() != '\n');  // clear buffer

        switch (choice) {
            case 1:
                start_typing_test(username);
                printf("\nPress ENTER to continue...");
                getchar();
                break;
            case 2:
                show_highscores();
                printf("\nPress ENTER to continue...");
                getchar();
                break;
            case 3:
                show_session_summary();
                printf("\nPress ENTER to continue...");
                getchar();
                break;
            case 4:
                show_session_summary();
                printf("\nThank you for playing Typing Hero. Bye, %s!\n", username);
                break;
            default:
                printf("Invalid choice. Try again.\n");
                printf("Press ENTER to continue...");
                getchar();
        }

    } while (choice != 4);

    return 0;
}
