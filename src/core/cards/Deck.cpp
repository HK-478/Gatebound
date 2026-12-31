//
// Created by Sharo on 27.12.2026.
//

#include "Deck.h"
#include "core/config/GameConfig.h"

#include <algorithm>
#include <random>
#include <sstream>

// =========================================================================
// 1. DECK MANAGEMENT (Clear, Shuffle, Draw, Discard, Play & Reward Sampling)
// =========================================================================
void Deck::clear()
{
    deck.clear();
    hand.clear();
    discard.clear();
    exhaust.clear();
    masterDeck.clear();
}

void Deck::shuffle(std::vector<Card>& cards)
{
    // Static Mersenne Twister RNG seeded once from hardware entropy
    static std::mt19937 rng(std::random_device{}());
    std::shuffle(cards.begin(), cards.end(), rng);
}

Card Deck::drawCard()
{
    if (static_cast<int>(hand.size()) >= GameConfig::combat().maxHandSize)
    {
        return Card{};
    }

    // If the draw pile is empty, recycle and reshuffle the discard pile automatically
    if (deck.empty())
    {
        if (discard.empty())
        {
            return Card{};
        }

        deck = std::move(discard);
        discard.clear();
        shuffle(deck);
    }

    Card drawn = deck.back();
    deck.pop_back();
    hand.push_back(drawn);
    return drawn;
}

void Deck::drawHand(int count)
{
    const int maxHand = GameConfig::combat().maxHandSize;
    for (int i = 0; i < count; ++i)
    {
        if (static_cast<int>(hand.size()) >= maxHand)
        {
            break;
        }
        if (deck.empty() && discard.empty())
        {
            break;
        }
        drawCard();
    }
}

void Deck::discardHand()
{
    for (const Card& card : hand)
    {
        discard.push_back(card);
    }
    hand.clear();
}

Card Deck::playCard(int handIndex)
{
    if (handIndex < 0 || handIndex >= static_cast<int>(hand.size()))
    {
        return Card{};
    }
    Card played = hand[handIndex];
    hand.erase(hand.begin() + handIndex);
    return played;
}

Card Deck::showCard()
{
    if (deck.empty())
    {
        return Card{};
    }
    return deck.back();
}

void Deck::resetForNewBattle()
{
    // Gather all cards from hand, discard, and exhaust back into the draw pile
    for (const Card& card : Deck::hand)
    {
        deck.push_back(card);
    }
    hand.clear();

    for (const Card& card : Deck::discard)
    {
        deck.push_back(card);
    }
    discard.clear();

    for (const Card& card : Deck::exhaust)
    {
        deck.push_back(card);
    }
    exhaust.clear();
}

std::vector<Card> Deck::drawRewardChoices(int count)
{
    std::vector<Card> pool = masterDeck;
    shuffle(pool);

    const std::size_t pickCount = std::min(pool.size(), static_cast<std::size_t>(std::max(0, count)));
    pool.resize(pickCount);
    return pool;
}

// =========================================================================
// 2. CSV CARD LOADER (Pure C++ Parser for assets/data/cards.csv)
// =========================================================================
bool Deck::loadFromCsv(const std::string& csvContent, const std::string& shipSet)
{
    // Always reset all piles before loading a fresh ship deck
    clear();

    std::istringstream fileStream(csvContent);
    std::string line;

    // Skip the CSV header row (id,ship_set,name,...)
    if (!std::getline(fileStream, line))
    {
        return false;
    }

    while (std::getline(fileStream, line))
    {
        // Strip trailing Windows CR ('\r') if present
        if (!line.empty() && line.back() == '\r')
        {
            line.pop_back();
        }

        if (line.empty())
        {
            continue;
        }

        // Split row into comma-separated fields (17 required columns + optional exhaust flag)
        std::vector<std::string> cols;
        std::istringstream lineStream(line);
        std::string field;
        while (std::getline(lineStream, field, ','))
        {
            cols.push_back(field);
        }

        if (cols.size() < 17)
        {
            continue;
        }

        // Keep cards belonging to the selected ship plus Universal fleet cards
        if (!shipSet.empty() && cols[1] != shipSet && cols[1] != "Universal")
        {
            continue;
        }

        try
        {
            Card card;
            card.id             = cols[0];
            card.shipSet        = cols[1];
            card.name           = cols[2];
            card.type           = cols[3];
            card.weaponClass    = cols[4];
            card.energyCost     = std::stoi(cols[5]);
            card.damage         = std::stoi(cols[6]);
            card.hits           = std::stoi(cols[7]);
            card.shield         = std::stoi(cols[8]);
            card.evasion        = std::stoi(cols[9]);
            card.hullRepair     = std::stoi(cols[10]);
            card.energyGain     = std::stoi(cols[11]);
            card.drawCards      = std::stoi(cols[12]);
            card.specialEffect  = cols[13];
            card.specialValue   = std::stoi(cols[14]);
            card.sprite         = cols[15];
            card.description    = cols[16];
            card.exhaust        = (cols.size() > 17 && cols[17] != "0");


            // Separate ship starter cards (active deck) from Universal cards (post-combat reward pool)
            if (cols[1] == shipSet)
                deck.push_back(card);

            if (cols[1] == "Universal")
                masterDeck.push_back(card);
        }
        catch (std::exception& e){
        }
    }

    shuffle(deck);
    shuffle(masterDeck);
    return !deck.empty();
}
