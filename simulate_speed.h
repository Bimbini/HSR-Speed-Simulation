#ifndef SIMULATE_SPEED_H
#define SIMULATE_SPEED_H

#include <stdio.h>
#include <stdbool.h>
#include "character_data.h"
#include "gauss.h"

#define IDX_UNDEF -1

typedef struct {
    const CharacterData *base;
    double currentSPD; // char speed in the stat screen
    double baseAV; // the formula 10000 / current speed
    double remainingAV; // AV left till its the characters turn
    double currentEnergy; // energy the character have currently
    int actionCount; // how many actions have been taken
    int ultCount; // how many ults have been casted
    bool hasEagle; // has eagle set / wind
    bool hasVonwacq; // has vonwacq set
    int DDDRefinement; // 0 = not ddd, 1 = S1, etc
    int advTargetIdx; // advance which character index
} TeamMember;

int getAVEndGame(double av, int endGame);

double getDDDAdvance(int refinement);

void makeMatrix(TeamMember team[4], int dpsIdx, int advIdx, int totalDesired, double maxAV, double totalDDDAdv, double aug[4][5]);

void runSimulation(TeamMember team[4], const char names[4][32], int dpsIdx, int advIdx, int totalDesired, double maxAV, int endGame);

#endif