//
// Created by Sharo on 27.12.2026.
//

#ifndef GATEBOUND_DECK_H
#define GATEBOUND_DECK_H

#include <vector>
#include "Card.h"


class Deck
{
    private:
        std::vector<Card*> cards;
        std::vector<Card*> hand;
        std::vector<Card*> discard;

    public:
        Deck();

        void addCard(Card* card);
        void removeCard(Card* card);
        void shuffle();
        void drawCard();
        void showDeck();

        bool loadFromCsv(const std::string& csvContent, const std::string& shipSet);

};


#endif //GATEBOUND_DECK_H