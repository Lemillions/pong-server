#ifndef PLAYER_H
#define PLAYER_H

#include "Racket.h"

class Player {
    private:
        Racket racket;
        bool connected = false;
        Player(const Racket& r) : racket(r) {}
        int input = 0;
    public:
        static Player createBluePlayer() {
            return Player(Racket::createBlueRacket());
        }
        static Player createRedPlayer() {
            return Player(Racket::createRedRacket());
        }
        Racket getRacket() const {
            return racket;
        }

        void setInput(int i) {
            input = i;
        }

        void moveRacket() {
            racket.move(input);
        }

        void setConnected(bool c) {
            connected = c;
        }
        
        bool isConnected() const {
            return connected;
        }
};

#endif
