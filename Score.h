#ifndef SCORE_H
#define SCORE_H

class Score {
    private:
        int blueScore;
        int redScore;
    public:
        Score() : blueScore(0), redScore(0) {}
        void incrementBlueScore() { blueScore++; }
        void incrementRedScore() { redScore++; }
        int getBlueScore() const { return blueScore; }
        int getRedScore() const { return redScore; }
};

#endif