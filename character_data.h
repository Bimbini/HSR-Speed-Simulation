#ifndef CHARACTER_DATA_H
#define CHARACTER_DATA_H

#include <stdbool.h>

typedef struct {
    // Base Character Info
    char path[20];
    double base_spd; // base character speed
    double start_advance; // for character with innate advance at the start of battle
    double max_energy; // base character energy to ult
    double start_energy; // for character with innate extra energy at the start of battle
    
    // Ult Energy Giving Info
    double ult_energy_battery; // gives how much energy after ulting
    bool ult_battery_is_team; // is this energy given to the selected only or team
    
    // Action Advance Related Info
    bool has_action_advance; // true if they have an action advance in kit
    double skill_advance; // 1.0 = 100%, 0.5 = 50%, 0.0 = none
    
    // Energy Related Stats
    double energy_gain; // energy gained after every action
    double ult_energy_refund; // always 5 energy after ulting
} CharacterData;

typedef struct {
    char name[32];
    const CharacterData *data;
} Character;

// ACTION ADVANCERS
static const CharacterData sunday_data =
{
    "Harmony",
    96.0,
    0.0,
    130.0,
    0.0,
    0.20, // give 20% energy 
    false,
    true,
    1.0,
    30.0,
    5.0
};

static const CharacterData sparkle_data =
{
    "Harmony",
    101.0,
    0.0,
    110.0,
    0.0,
    0.0,
    false,
    true,
    0.5,
    30.0,
    5.0
};

static const CharacterData bronya_data =
{
    "Harmony",
    99.0,
    0.0,
    120.0,
    0.0,
    0.0,
    false,
    true,
    1.0,
    30.0,
    5.0
};

// DPS
static const CharacterData anaxa_data =
{
    "Erudition",
    97.0,
    0.0,
    140.0,
    0.0,
    0.0,
    false,
    false,
    0.0,
    60.0, // two skills in one turn
    5.0
};

static const CharacterData dhil_data =
{
    "Destruction",
    102.0,
    0.0,
    140.0,
    0.0,
    0.0,
    false,
    false,
    0.0,
    40.0, // enchanced basic
    5.0
};

static const CharacterData destructiontb_data = {
    "Destruction",
    100.0,
    0.0,
    120.0,
    0.0,
    0.0,
    false,
    false,
    0.0,
    30.0,
    5.0
};

// SUPPORTS
static const CharacterData tribbie_data =
{
    "Harmony",
    96.0,
    0.0,
    120.0,
    30.0, // trace energy
    0.0,
    false,
    false,
    0.0,
    30.0,
    5.0
};

static const CharacterData ruanmei_data =
{
    "Harmony",
    104.0,
    0.0,
    130.0,
    30.0, // use skill from technique
    0.0,
    false,
    false,
    0.0,
    30.0,
    5.0
};

static const CharacterData tingyun_data =
{
    "Harmony",
    112.0,
    0.0,
    130.0,
    100.0, // assume instant start with ult from technique
    0.0,
    false,
    false,
    0.0,
    30.0,
    5.0
};

// SUSTAINS
static const CharacterData huohuo_data =
{
    "Abundance",
    98.0,
    0.0,
    140.0,
    0.0,
    0.20, // give energy to whole team except herself
    true,
    false,
    0.0,
    20.0,
    5.0
};

static const CharacterData dhpt_data =
{
    "Preservation",
    97.0,
    0.4, // advance 40% at the start of battle trace
    135.0,
    30.0, // start with skill
    0.0,
    false,
    false,
    0.0,
    20.0,
    5.0
};

static const Character allcharacters[] = {
    // ACTION ADVANCERS
    {"sunday", &sunday_data},
    {"sparkle", &sparkle_data},
    {"bronya", &bronya_data},

    // DPS
    {"anaxagoras", &anaxa_data},
    {"anaxa", &anaxa_data},
    {"dan heng imbibitor lunae", &dhil_data},
    {"dan heng il", &dhil_data},
    {"dhil", &dhil_data},
    {"imbibitor lunae", &dhil_data},
    {"trailblazer destruction", &destructiontb_data},
    {"destruction trailblazer", &destructiontb_data},
    {"destruction tb", &destructiontb_data},
    {"destruction mc", &destructiontb_data},
    {"dmc", &destructiontb_data},

    // SUPPORTS
    {"tribbie", &tribbie_data},
    {"ruan mei", &ruanmei_data},
    {"ruanmei", &ruanmei_data},
    {"tingyun", &tingyun_data},

    // SUSTAINS
    {"huohuo", &huohuo_data},
    {"huo huo", &huohuo_data},
    {"dan heng pt", &dhpt_data},
    {"dhpt", &dhpt_data},
    {"dan heng permansor terrae", &dhpt_data},
    {"permansor terrae", &dhpt_data}
};

#endif