#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CANDIDATES 20
#define MAX_VOTERS 100
#define MAX_NAME 50
#define MAX_ID 20
#define ADMIN_PIN "1234"

#define CAND_FILE "candidates.dat"
#define VOTER_FILE "voters.dat"

typedef struct {
    int id;
    char name[MAX_NAME];
    char party[MAX_NAME];
    int votes;
} Candidate;

typedef struct {
    char voter_id[MAX_ID];
    char name[MAX_NAME];
    int has_voted;
} Voter;

Candidate candidates[MAX_CANDIDATES];
Voter voters[MAX_VOTERS];
int cand_count = 0;
int voter_count = 0;

void clear_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void save_data(void) {
    FILE *fc = fopen(CAND_FILE, "wb");
    if (fc != NULL) {
        fwrite(&cand_count, sizeof(int), 1, fc);
        fwrite(candidates, sizeof(Candidate), cand_count, fc);
        fclose(fc);
    }

    FILE *fv = fopen(VOTER_FILE, "wb");
    if (fv != NULL) {
        fwrite(&voter_count, sizeof(int), 1, fv);
        fwrite(voters, sizeof(Voter), voter_count, fv);
        fclose(fv);
    }
}

void seed_defaults(void) {
    cand_count = 3;
    candidates[0] = (Candidate){1, "Aarav Sharma", "Tech Forward", 0};
    candidates[1] = (Candidate){2, "Meera Nair", "Green Campus", 0};
    candidates[2] = (Candidate){3, "Rohan Verma", "Student Unity", 0};

    voter_count = 3;
    voters[0] = (Voter){"VOT101", "Ananya Rao", 0};
    voters[1] = (Voter){"VOT102", "Kabir Singh", 0};
    voters[2] = (Voter){"VOT103", "Priya Menon", 0};

    save_data();
}

void load_data(void) {
    FILE *fc = fopen(CAND_FILE, "rb");
    FILE *fv = fopen(VOTER_FILE, "rb");

    if (fc == NULL || fv == NULL) {
        if (fc) fclose(fc);
        if (fv) fclose(fv);
        seed_defaults();
        return;
    }

    fread(&cand_count, sizeof(int), 1, fc);
    fread(candidates, sizeof(Candidate), cand_count, fc);
    fclose(fc);

    fread(&voter_count, sizeof(int), 1, fv);
    fread(voters, sizeof(Voter), voter_count, fv);
    fclose(fv);
}

void cast_vote(void) {
    char id_input[MAX_ID];
    int choice;

    printf("\n--- VOTER PORTAL ---\n");
    printf("Enter Voter ID (e.g., VOT101): ");
    scanf("%19s", id_input);
    clear_input();

    int voter_idx = -1;
    for (int i = 0; i < voter_count; i++) {
        if (strcmp(voters[i].voter_id, id_input) == 0) {
            voter_idx = i;
            break;
        }
    }

    if (voter_idx == -1) {
        printf("[Error] Voter ID '%s' is not registered.\n", id_input);
        return;
    }

    if (voters[voter_idx].has_voted) {
        printf("[Blocked] %s (%s) has already cast a vote.\n",
               voters[voter_idx].name, voters[voter_idx].voter_id);
        return;
    }

    if (cand_count == 0) {
        printf("[Info] No candidates available yet.\n");
        return;
    }

    printf("\nWelcome, %s! Choose a candidate:\n", voters[voter_idx].name);
    for (int i = 0; i < cand_count; i++) {
        printf("  %d. %s (%s)\n", candidates[i].id, candidates[i].name, candidates[i].party);
    }

    printf("Enter Candidate ID: ");
    if (scanf("%d", &choice) != 1) {
        clear_input();
        printf("[Error] Invalid numeric input.\n");
        return;
    }
    clear_input();

    for (int i = 0; i < cand_count; i++) {
        if (candidates[i].id == choice) {
            candidates[i].votes++;
            voters[voter_idx].has_voted = 1;
            save_data();
            printf("[Success] Vote recorded for %s. Thank you!\n", candidates[i].name);
            return;
        }
    }

    printf("[Error] Invalid Candidate ID.\n");
}

void add_candidate(void) {
    if (cand_count >= MAX_CANDIDATES) {
        printf("[Error] Maximum candidate limit reached.\n");
        return;
    }

    Candidate c;
    c.id = (cand_count == 0) ? 1 : candidates[cand_count - 1].id + 1;
    c.votes = 0;

    printf("Enter Candidate Name: ");
    fgets(c.name, MAX_NAME, stdin);
    c.name[strcspn(c.name, "\n")] = '\0';

    printf("Enter Party / Group Name: ");
    fgets(c.party, MAX_NAME, stdin);
    c.party[strcspn(c.party, "\n")] = '\0';

    candidates[cand_count++] = c;
    save_data();
    printf("[Added] Candidate #%d: %s (%s)\n", c.id, c.name, c.party);
}

void register_voter(void) {
    if (voter_count >= MAX_VOTERS) {
        printf("[Error] Maximum voter limit reached.\n");
        return;
    }

    Voter v;
    v.has_voted = 0;

    printf("Enter New Voter ID (no spaces): ");
    scanf("%19s", v.voter_id);
    clear_input();

    for (int i = 0; i < voter_count; i++) {
        if (strcmp(voters[i].voter_id, v.voter_id) == 0) {
            printf("[Error] Voter ID '%s' already exists.\n", v.voter_id);
            return;
        }
    }

    printf("Enter Voter Full Name: ");
    fgets(v.name, MAX_NAME, stdin);
    v.name[strcspn(v.name, "\n")] = '\0';

    voters[voter_count++] = v;
    save_data();
    printf("[Registered] %s (%s)\n", v.name, v.voter_id);
}

void show_results(void) {
    int total_votes = 0;
    int max_votes = -1;
    int tie_count = 0;

    printf("\n================ ELECTION RESULTS ================\n");
    for (int i = 0; i < cand_count; i++) {
        total_votes += candidates[i].votes;
        if (candidates[i].votes > max_votes) {
            max_votes = candidates[i].votes;
        }
    }

    for (int i = 0; i < cand_count; i++) {
        double pct = (total_votes > 0) ? (candidates[i].votes * 100.0 / total_votes) : 0.0;
        printf("  [%d] %-18s | %-15s | %d votes (%.1f%%)\n",
               candidates[i].id, candidates[i].name, candidates[i].party,
               candidates[i].votes, pct);
        if (candidates[i].votes == max_votes && max_votes > 0) {
            tie_count++;
        }
    }

    printf("--------------------------------------------------\n");
    printf("Total Votes Cast: %d / %d registered voters\n", total_votes, voter_count);

    if (total_votes == 0) {
        printf("Status: No votes cast yet.\n");
    } else if (tie_count > 1) {
        printf("Result: TIE between %d candidates with %d votes each!\n", tie_count, max_votes);
    } else {
        for (int i = 0; i < cand_count; i++) {
            if (candidates[i].votes == max_votes) {
                printf("Leader / Winner: %s (%s) with %d votes\n",
                       candidates[i].name, candidates[i].party, max_votes);
                break;
            }
        }
    }
    printf("==================================================\n");
}

void reset_election(void) {
    for (int i = 0; i < cand_count; i++) {
        candidates[i].votes = 0;
    }
    for (int i = 0; i < voter_count; i++) {
        voters[i].has_voted = 0;
    }
    save_data();
    printf("[Reset] All vote counts and voter statuses cleared.\n");
}

void admin_panel(void) {
    char pin[20];
    printf("\nEnter Admin PIN (default: 1234): ");
    scanf("%19s", pin);
    clear_input();

    if (strcmp(pin, ADMIN_PIN) != 0) {
        printf("[Denied] Incorrect Admin PIN.\n");
        return;
    }

    int choice;
    while (1) {
        printf("\n--- ADMIN DASHBOARD ---\n");
        printf("1. Add Candidate\n");
        printf("2. Register Voter\n");
        printf("3. View Live Results & Winner\n");
        printf("4. Reset Election Votes\n");
        printf("5. Back to Main Menu\n");
        printf("Select option: ");

        if (scanf("%d", &choice) != 1) {
            clear_input();
            printf("[Error] Enter a valid number.\n");
            continue;
        }
        clear_input();

        switch (choice) {
            case 1: add_candidate(); break;
            case 2: register_voter(); break;
            case 3: show_results(); break;
            case 4: reset_election(); break;
            case 5: return;
            default: printf("[Error] Invalid option.\n");
        }
    }
}

int main(void) {
    load_data();
    int choice;

    while (1) {
        printf("\n==========================================\n");
        printf("       ONLINE VOTING SYSTEM (C MINI)      \n");
        printf("==========================================\n");
        printf("1. Voter Portal (Cast Vote)\n");
        printf("2. Admin Dashboard (PIN Required)\n");
        printf("3. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            clear_input();
            printf("[Error] Please enter a number (1-3).\n");
            continue;
        }
        clear_input();

        switch (choice) {
            case 1: cast_vote(); break;
            case 2: admin_panel(); break;
            case 3:
                save_data();
                printf("Data saved. Exiting...\n");
                return 0;
            default:
                printf("[Error] Invalid choice.\n");
        }
    }
}
