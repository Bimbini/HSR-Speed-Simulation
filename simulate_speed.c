#include "simulate_speed.h"

int getCycleEndGame(double av, int endGame)
{
    int zeroCycleAV = 0;
    // MoC and PF
    if (endGame == 1 || endGame == 2)
    {
        zeroCycleAV = 150.0;
    }
    // Anomaly
    else if (endGame == 4)
    {
        zeroCycleAV = 300.0;
    }

    // cycle calc
    if (av <= zeroCycleAV) // zero cycle 
    {
        return 0;
    }
    else
    {
        return (1 + (int)((av - zeroCycleAV) / 100.0));
    }
}

// translate refinement rank on DDD to action advance
double getDDDAdvance(int refinement)
{
    if (refinement == 0)
    {
        return 0.0;
    }
    else if (refinement == 1)
    {
        return 0.16;
    }
    else if (refinement == 2)
    {
        return 0.18;
    }
    else if (refinement == 3)
    {
        return 0.20;
    }
    else if (refinement == 4)
    {
        return 0.22;
    }
    else if (refinement == 5)
    {
        return 0.24;
    }
}

// make the matrix for gauss to find the needed speed to reach an amount of turns
void makeMatrix(TeamMember team[4], int dpsIdx, int advIdx, int totalDesired, double maxAV, double totalDDDAdv, double aug[4][5])
{
    int R = 4;
    int C = 5;

    // set matrix to current spd
    for (int i = 0; i < R; i++)
    {
        for (int j = 0; j < C; j++)
        {
            aug[i][j] = 0.0;
        }
        aug[i][i] = 1.0;
        aug[i][C - 1] = team[i].currentSPD;
    }

    // DDD advance
    double pDDDTot = totalDDDAdv;

    // check for action advance character
    bool hasAdvancer = (advIdx != IDX_UNDEF);

    // setup the matrix to include external action advance sources
    // 50% action advance, focus on the action advance character to be fast, hyperspeed setup
    if (hasAdvancer && team[advIdx].base->skill_advance == 0.5)
    {
        // check for eagle or wind set
        double pEagleAdv = 0.0;
        if (team[advIdx].hasEagle)
        {
            pEagleAdv = 0.25 * team[advIdx].ultCount;
        }

        // check for starting advance
        double pStartAdv = team[advIdx].base->start_advance;
        if (team[advIdx].hasVonwacq && team[advIdx].currentSPD >= 120.0)
        {
            pStartAdv = pStartAdv + 0.40;
        }

        // calculate the spd needed for action advancer after all the action advances
        double effTurns = (double)totalDesired - pDDDTot - pEagleAdv - pStartAdv;
        aug[advIdx][advIdx] = 1.0;
        aug[advIdx][C - 1] = (10000.0 * effTurns) / (maxAV - 0.5); // extra buffer so it doesnt land right on the cycle
    }
    // action advance 100%
    // focus on both the dps and the action advancer to make a minus one setup
    else if (hasAdvancer && team[advIdx].base->skill_advance == 1.0)
    {
        double pEagleAdv = 0.0;
        if (team[advIdx].hasEagle)
        {
            pEagleAdv = 0.25 * team[advIdx].ultCount;
        }

        double pStartAdv = team[advIdx].base->start_advance;
        if (team[advIdx].hasVonwacq && team[advIdx].currentSPD >= 120.0)
        {
            pStartAdv = pStartAdv + 0.40;
        }

        // action advance will double the dps turn
        double effTurns = ceil(totalDesired / 2.0) - pDDDTot - pEagleAdv - pStartAdv;

        // calculate the spd needed for action advancer so they fit inside maxAV
        aug[advIdx][advIdx] = 1.0;
        aug[advIdx][C - 1] = (10000.0 * effTurns) / (maxAV - 0.5); // extra buffer again

        // change the dps speed to be a minus one setup (dps spd = action advancer spd + 1)
        aug[dpsIdx][dpsIdx] = 1.0;
        aug[dpsIdx][advIdx] = -1.0;
        aug[dpsIdx][C - 1] = 1.0;
    }
    // no action advance character
    else
    {
        // Solo DPS
        double pEagleDPS = 0.0;
        if (team[dpsIdx].hasEagle)
        {
            pEagleDPS = 0.25 * team[dpsIdx].ultCount;
        }

        double pStartDPS = team[dpsIdx].base->start_advance;
        if (team[dpsIdx].hasVonwacq && team[dpsIdx].currentSPD >= 120.0)
        {
            pStartDPS = pStartDPS + 0.40;
        }

        // calc spd needed
        double effTurns = (double)totalDesired - pDDDTot - pEagleDPS - pStartDPS;
        aug[dpsIdx][dpsIdx] = 1.0;
        aug[dpsIdx][C - 1] = (10000.0 * effTurns) / (maxAV - 0.5);
    }
}

// do the simulation
void runSimulation(TeamMember team[4], const char names[4][32], int dpsIdx, int advIdx, int totalDesired, double maxAV, int endGame)
{
    int R = 4;
    double totalDDDAdv = 0.0;

    // setup simulation state for characters
    for (int i = 0; i < R; i++)
    {
        // count baseAV just from spd
        team[i].baseAV = 10000.0 / team[i].currentSPD;

        // find action advance at the start
        double startAdv = team[i].base->start_advance;
        if (team[i].hasVonwacq)
        {
            if (team[i].currentSPD >= 120.0)
            {
                startAdv = startAdv + 0.40;
            }
            else
            {
                printf("[Note] %s has Vonwacq equipped, but SPD (%.2f) is below 120.0, so effect is not active!\n", names[i], team[i].currentSPD);
            }
        }
        if (startAdv > 1.0) // overflow
        {
            startAdv = 1.0;
        }
        // count starting av
        team[i].remainingAV = team[i].baseAV * (1.0 - startAdv);

        // count starting energy
        team[i].currentEnergy = (team[i].base->max_energy * 0.50) + team[i].base->start_energy;
        if (team[i].currentEnergy > team[i].base->max_energy)
        {
            team[i].currentEnergy = team[i].base->max_energy;
        }

        team[i].actionCount = 0;
        team[i].ultCount = 0;
    }

    printf("\n{Turn Order Simulation}\n");
    printf("Clear in %d AV\n", (int)ceil(maxAV));
    printf("------------------------------------------------------------------------------------------\n");
    if (endGame == 3)
    {
        printf("%-6s | %-24s | %-10s | %s\n", "AV", "Character", "Act Number", "Extra Actions");
    }
    else
    {
        printf("%-6s | %-6s | %-24s | %-10s | %s\n", "AV", "Cycle", "Character", "Act Number", "Extra Actions");
    }
    printf("------------------------------------------------------------------------------------------\n");

    // combat turn order loop
    double elapsedAV = 0.0;
    while (elapsedAV <= maxAV)
    {
        // find character that has the smallest remainingAV (moves next)
        int character = 0;
        for (int i = 1; i < R; i++)
        {
            if (team[i].remainingAV < team[character].remainingAV)
            {
                character = i;
            }
        }

        // check if its already exceeding the cycle
        double dt = team[character].remainingAV;
        if (elapsedAV + dt > maxAV)
        {
            break;
        }

        // move every AV up
        for (int i = 0; i < R; i++)
        {
            team[i].remainingAV = team[i].remainingAV - dt;
        }
        elapsedAV = elapsedAV + dt;

        // character takes a turn
        team[character].actionCount++;
        team[character].remainingAV = team[character].baseAV;
        team[character].currentEnergy = team[character].currentEnergy + team[character].base->energy_gain;

        int cycle = 0;
        if (endGame != 3)
        {
            cycle = getCycleEndGame(elapsedAV, endGame);
        }

        if (endGame == 3)
        {
            printf("%-6d | %-24s | %-10d |", (int)ceil(elapsedAV), names[character], team[character].actionCount);
        }
        else
        {
            printf("%-6d | %-6d | %-24s | %-10d |", (int)ceil(elapsedAV), cycle, names[character], team[character].actionCount);
        }

        // action advance character turn
        bool canAdvance = (team[character].base->has_action_advance && team[character].advTargetIdx != IDX_UNDEF);
        if (canAdvance)
        {
            // bring up the character
            int t = team[character].advTargetIdx;
            double advVal = team[character].base->skill_advance * team[t].baseAV;
            if (team[t].remainingAV > advVal)
            {
                team[t].remainingAV = team[t].remainingAV - advVal;
            }
            else
            {
                team[t].remainingAV = 0.0;
            }
            printf(" Action Advance %s by %.0f%%", names[t], team[character].base->skill_advance * 100.0);
        }

        // check if can cast ult
        if (team[character].currentEnergy >= team[character].base->max_energy)
        {
            team[character].ultCount++;
            team[character].currentEnergy = team[character].base->ult_energy_refund;
            printf(" Use Ult");

            // give energy to other character
            if (team[character].base->ult_energy_battery > 0.0)
            {
                if (team[character].base->ult_battery_is_team)
                {
                    for (int i = 0; i < R; i++)
                    {
                        if (i == character)
                        {
                            continue;
                        }
                        team[i].currentEnergy = team[i].currentEnergy + (team[i].base->max_energy * team[character].base->ult_energy_battery);

                        if (team[i].currentEnergy > team[i].base->max_energy)
                        {
                            team[i].currentEnergy = team[i].base->max_energy;
                        }
                    }
                }
                else if (team[character].advTargetIdx != IDX_UNDEF)
                {
                    int t = team[character].advTargetIdx;
                    double gift = team[t].base->max_energy * team[character].base->ult_energy_battery;
                    // cover for sunday give energy
                    if (gift < 40.0)
                    {
                        gift = 40.0;
                    }
                    team[t].currentEnergy = team[t].currentEnergy + gift;
                    if (team[t].currentEnergy > team[t].base->max_energy)
                    {
                        team[t].currentEnergy = team[t].base->max_energy;
                    }
                }
            }

            // eagle or wind set
            if (team[character].hasEagle)
            {
                double w = 0.25 * team[character].baseAV;
                if (team[character].remainingAV > w)
                {
                    team[character].remainingAV = team[character].remainingAV - w;
                }
                else
                {
                    team[character].remainingAV = 0.0;
                }
                printf(" +Eagle (25%%)");
            }

            // DDD
            double dddPct = getDDDAdvance(team[character].DDDRefinement);
            if (dddPct > 0.0)
            {
                totalDDDAdv = totalDDDAdv + dddPct;
                for (int i = 0; i < R; i++)
                {
                    double d = dddPct * team[i].baseAV;
                    if (team[i].remainingAV > d)
                    {
                        team[i].remainingAV = team[i].remainingAV - d;
                    }
                    else
                    {
                        team[i].remainingAV = 0.0;
                    }
                }
                printf(" +DDD S%d (%.0f%%)", team[character].DDDRefinement, dddPct * 100.0);
            }
        }
        printf("\n");
    }

    // check if already did the amount of turns wanted
    printf("------------------------------------------------------------------------------------------\n");
    printf("Target DPS (%s) Actions: %d\nAchieved: %d\n", names[dpsIdx], totalDesired, team[dpsIdx].actionCount);

    if (team[dpsIdx].actionCount >= totalDesired)
    {
        printf("Current speed reached the target total actions!\n\n");
        return;
    }

    // if not reached, do gauss to find the minimal speed needed to reach it
    printf("Did not reach the target total actions. Finding recommended speed to reach it with gauss\n\n");

    double aug[4][5];
    double solution[4];
    makeMatrix(team, dpsIdx, advIdx, totalDesired, maxAV, totalDDDAdv, aug);

    // if found solution then print the required speed
    if (gauss(aug, solution) == 1)
    {
        printf("Recommended Speeds:\n");
        for (int i = 0; i < R; i++)
        {
            double reqSPD = solution[i];

            // round up for display like the game
            int displayCurrSPD = (int)ceil(team[i].currentSPD);
            int displayReqSPD = (int)ceil(reqSPD);
            double diff = reqSPD - team[i].currentSPD;

            printf("  %s: Current %d (%.2f) -> Required %d (%.2f) [SPD (%.2f)]\n", names[i], displayCurrSPD, team[i].currentSPD, displayReqSPD, reqSPD, diff);
        }

        printf("\n");
    }
    else
    {
        printf("Error: Linear system has no unique solution.\n\n");
    }
}