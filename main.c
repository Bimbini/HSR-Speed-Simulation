#include <stdio.h>
#include <math.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>

#include "character_data.h"
#include "simulate_speed.h"

// function to make user input lower case
void makeLowerCase(char string[])
{
    int i;
    for (i = 0; string[i] != '\0'; i = i + 1)
    {
        string[i] = tolower(string[i]);
    }
}

// function to search if name exists in list, return index (if not found, return -1)
int findCharacter(char* name, const Character namelist[], int neff)
{
    int i, found;
    char inputLower[32];
    char listLower[32];

    strncpy(inputLower, name, 30);
    inputLower[30] = '\0';
    makeLowerCase(inputLower);

    i = 0;
    found = 0;

    while (i < neff && found == 0)
    {
        strncpy(listLower, namelist[i].name, 30);
        listLower[30] = '\0';
        makeLowerCase(listLower);

        if (strncmp(inputLower, listLower, 30) == 0)
        {
            found = 1;
        }
        else
        {
            i = i + 1;
        }
    }

    if (found == 1)
    {
        return i;
    }
    else
    {
        return IDX_UNDEF;
    }
}

// function to find the first action advancer in the team, return slot index (if not found, return -1)
int findActionAdvancer(TeamMember team[4])
{
    int i, found;

    i = 0;
    found = 0;

    while (i < 4 && found == 0)
    {
        if (team[i].base->has_action_advance == true)
        {
            found = 1;
        }
        else
        {
            i = i + 1;
        }
    }

    if (found == 1)
    {
        return i;
    }
    else
    {
        return IDX_UNDEF;
    }
}

int main()
{
    TeamMember team[4];
    char names[4][32];
    int totalCharacters = sizeof(allcharacters) / sizeof(allcharacters[0]);

    printf("--- HSR Turn Order Simulation ---\n");

    // pick end game
    int endGame = 0;
    printf("Select End Game\n");
    printf("  1. Memory of Chaos (150 AV Cycle 0)\n");
    printf("  2. Pure Fiction (150 AV Cycle 0)\n");
    printf("  3. Apocalyptic Shadow (AV Limit, 2000 AV)\n");
    printf("  4. Anomaly Arbitration (300 AV Cycle 0)\n");
    printf("  [Note] All cycles after 0 are 100 AV each\n");

    while (endGame < 1 || endGame > 4)
    {
        printf("Choice (1-4): ");
        scanf("%d", &endGame);
        if (endGame < 1 || endGame > 4)
        {
            printf("Invalid choice number. Please enter 1 to 4.\n");
        }
    }

    double maxAV = 150.0;
    int targetCycle = -1;
    double targetScoreAV = -1.0;
    if (endGame == 1)
    {
        while (targetCycle < 0 || targetCycle > 45)
        {
            printf("\nEnter target cycle to clear at: ");
            scanf("%d", &targetCycle);
            if (targetCycle < 0 || targetCycle > 45)
            {
                printf("Invalid cycle number. Please enter 0 <= cycle <= 45.\n");
            }
        }
        maxAV = 150.0 + (targetCycle * 100.0);
    }
    else if (endGame == 2)
    {
        while (targetCycle < 0 || targetCycle > 4)
        {
            printf("\nEnter target cycle to clear at: ");
            scanf("%d", &targetCycle);
            if (targetCycle < 0 || targetCycle > 4)
            {
                printf("Invalid cycle number. Please enter 0 <= cycle <= 4.\n");
            }
        }
        maxAV = 150.0 + (targetCycle * 100.0);
    }
    else if (endGame == 3)
    {
        while (targetScoreAV < 0.0 || targetScoreAV >= 2000.0)
        {
            printf("\nEnter target AV clear for APOC: ");
            scanf("%lf", &targetScoreAV);
            if (targetScoreAV < 0.0 || targetScoreAV >= 2000.0)
            {
                printf("Invalid AV limit. Please enter 0 <= target AV < 2000.\n");
            }
        }
        maxAV = 2000.0 - targetScoreAV;
    }
    else if (endGame == 4)
    {
        while (targetCycle < 0 || targetCycle > 6)
        {
            printf("\nEnter target cycle to clear at: ");
            scanf("%d", &targetCycle);
            if (targetCycle < 0 || targetCycle > 6)
            {
                printf("Invalid cycle. Please enter 0 <= cycle <= 6.\n");
            }
        }
        maxAV = 300.0 + (targetCycle * 100.0);
    }

    // team setup
    printf("\n{Enter Team Details}");
    for (int i = 0; i < 4; i++)
    {
        int charId = IDX_UNDEF;
        while (charId == IDX_UNDEF)
        {
            printf("\nPosition %d\n  Character Name: ", i+1);
            scanf(" %31[^\n]", names[i]);

            charId = findCharacter(names[i], allcharacters, totalCharacters);
            if (charId == IDX_UNDEF)
            {
                printf("  Character '%s' not found. Please input again.\n", names[i]);
            }
        }
        team[i].base = allcharacters[charId].data;

        team[i].currentSPD = -1.0;
        while (team[i].currentSPD <= 0.0)
        {
            printf("  Base SPD: %.0f\n", team[i].base->base_spd);
            printf("  Current SPD (seen on stat screen): ");
            scanf("%lf", &team[i].currentSPD);
            if (team[i].currentSPD <= 0.0)
            {
                printf("  Invalid SPD. Please enter spd > 0.\n");
            }
        }

        int eagleInput = -1;
        while (eagleInput != 0 && eagleInput != 1)
        {
            printf("  4pc Eagle / Wind Set? (1 = Yes, 0 = No): ");
            scanf("%d", &eagleInput);
            if (eagleInput != 0 && eagleInput != 1)
            {
                printf("  Invalid input. Please enter 1 or 0.\n");
            }
        }
        team[i].hasEagle = (eagleInput == 1);

        int vonwacqInput = -1;
        while (vonwacqInput != 0 && vonwacqInput != 1)
        {
            printf("  Sprightly Vonwacq? (1 = Yes, 0 = No): ");
            scanf("%d", &vonwacqInput);
            if (vonwacqInput != 0 && vonwacqInput != 1)
            {
                printf("  Invalid input. Please enter 1 or 0.\n");
            }
        }
        team[i].hasVonwacq = (vonwacqInput == 1);

        if (strcmp(team[i].base->path, "Harmony") == 0)
        {
            team[i].DDDRefinement = -1;
            while (team[i].DDDRefinement < 0 || team[i].DDDRefinement > 5)
            {
                printf("  DDD Refinement (1-5 = S1-S5, 0 = No DDD): ");
                scanf("%d", &team[i].DDDRefinement);
                if (team[i].DDDRefinement < 0 || team[i].DDDRefinement > 5)
                {
                    printf("  Invalid input. Please enter 0 to 5.\n");
                }
            }
        }
        else
        {
            team[i].DDDRefinement = 0;
        }

        team[i].advTargetIdx = IDX_UNDEF;
        team[i].baseAV = 0.0;
        team[i].remainingAV = 0.0;
        team[i].currentEnergy = 0.0;
        team[i].actionCount = 0;
        team[i].ultCount = 0;
    }

    // pick dps and support
    int dpsIdx = -1;
    while (dpsIdx < 1 || dpsIdx > 4)
    {
        printf("\nWhich position is your Main DPS? (1-4): ");
        scanf("%d", &dpsIdx);
        if (dpsIdx < 1 || dpsIdx > 4)
        {
            printf("Invalid slot. Please enter 1 to 4.\n");
        }
    }
    dpsIdx = dpsIdx - 1;

    int advIdx = findActionAdvancer(team);
    if (advIdx != IDX_UNDEF)
    {
        printf("{Assuming %s as Action Advancer Support}\n", names[advIdx]);
        team[advIdx].advTargetIdx = dpsIdx;
    }
    else
    {
        printf("{No Action Advancer found in team}\n");
    }

    // target the user wants
    int totalAction = 0;
    while (totalAction <= 0)
    {
        printf("\nTotal actions %s has to take within %d AV: ", names[dpsIdx], (int)ceil(maxAV));
        scanf("%d", &totalAction);
        if (totalAction <= 0)
        {
            printf("Invalid amount of actions. Please enter actions > 0.\n");
        }
    }

    runSimulation(team, names, dpsIdx, advIdx, totalAction, maxAV, endGame);

    return 0;
}