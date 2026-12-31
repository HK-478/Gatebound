//
// Created by Sharo on 27.12.2026.
//

#ifndef GATEBOUND_DECK_H
#define GATEBOUND_DECK_H

#include <string>
#include <vector>
#include "Card.h"

// =========================================================================
// DECK CLASS (Static Card Manager for Draw, Hand, Discard, Exhaust & Reward Pool)
// =========================================================================
class Deck
{
    public:
        // =========================================================================
        // 1. STATIC-ONLY CLASS (Prevent Instantiation & Copying)
        // =========================================================================
        Deck() = delete;
        Deck(const Deck&) = delete;
        Deck& operator=(const Deck&) = delete;

        // =========================================================================
        // 2. CARD PILES (Value Storage Avoids Raw Pointer Leaks & Fits UI Directly)
        // =========================================================================
        inline static std::vector<Card> deck;
        inline static std::vector<Card> hand;
        inline static std::vector<Card> discard;
        inline static std::vector<Card> exhaust;
        inline static std::vector<Card> masterDeck;

        static auto begin() { return deck.begin(); }
        static auto end() { return deck.end(); }

        // =========================================================================
        // 3. DECK OPERATIONS
        // =========================================================================
        static void clear();
        static void addCard(const Card& card) { deck.push_back(card); }
        static void shuffle(std::vector<Card>& cards);
        static Card drawCard();
        static void drawHand(int count);
        static void discardHand();
        static Card playCard(int handIndex);
        static Card showCard();
        static void resetForNewBattle();
        static std::vector<Card> drawRewardChoices(int count = 3);

        // =========================================================================
        // 4. DATA LOADING (Pure C++ CSV Parser)
        // =========================================================================
        static bool loadFromCsv(const std::string& csvContent, const std::string& shipSet);
};

#endif //GATEBOUND_DECK_H
