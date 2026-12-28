//
// Created by Sharo on 27.12.2026.
//

#ifndef GATEBOUND_CARD_H
#define GATEBOUND_CARD_H

#include <string>

// =========================================================================
// CARD DATA STRUCT (Matches 17-Column Schema in assets/data/cards.csv)
// =========================================================================
struct Card
{
    // =========================================================================
    // 1. IDENTITY & CLASSIFICATION
    // =========================================================================
    std::string id;
    std::string ship_set;
    std::string name;
    std::string type;
    std::string weapon_class;

    // =========================================================================
    // 2. COMBAT VALUES & RESOURCE COSTS
    // =========================================================================
    int energy_cost = 0;
    int damage = 0;
    int hits = 0;
    int shield = 0;
    int evasion = 0;
    int hull_repair = 0;
    int energy_gain = 0;
    int draw_cards = 0;

    // =========================================================================
    // 3. SPECIAL EFFECTS & UI PRESENTATION
    // =========================================================================
    std::string special_effect = "NONE";
    int special_value = 0;
    std::string sprite;
    std::string description;
};

#endif //GATEBOUND_CARD_H
