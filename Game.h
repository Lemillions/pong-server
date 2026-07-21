#ifndef GAME_H
#define GAME_H

#include "Player.h"
#include "Ball.h"
#include "Goal.h"
#include "Wall.h"
#include "Position.h"
#include "Force.h"
#include "Score.h"
#include "Collider.h"
#include <cstdlib>

struct PositionStruct {
    int x;
    int y;
};

struct ForceStruct {
    int x;
    int y;
};

struct ScoreStruct {
    int blueScore;
    int redScore;
};

struct GameState {
    PositionStruct ballPosition;
    ForceStruct ballForce;
    PositionStruct blueRacketPosition;
    PositionStruct redRacketPosition;
    ScoreStruct score;
};

class Game {
    private:
        Player bluePlayer;
        Player redPlayer;
        Ball ball{};
        Goal blueGoal;
        Goal redGoal;
        Wall topWall;
        Wall bottomWall;
        Score score{};
        Game(
            const Player& bp,
            const Player& rp,
            const Goal& bg,
            const Goal& rg,
            const Wall& tw,
            const Wall& bw
        ) : bluePlayer(bp),
            redPlayer(rp),
            blueGoal(bg),
            redGoal(rg),
            topWall(tw),
            bottomWall(bw) {}

        void resetBall() {
            ball.resetPosition();
            startBall();
        }

        bool wasBlueGoal() const {
            return Collider::hasCollision(
                ball.getPosition(),
                ball.getSize(),
                blueGoal.getPosition(),
                blueGoal.getSize()
            );
        }

        bool wasRedGoal() const {
            return Collider::hasCollision(
                ball.getPosition(),
                ball.getSize(),
                redGoal.getPosition(),
                redGoal.getSize()
            );
        }

        bool wasWallHit() const {
            return Collider::hasCollision(
                ball.getPosition(),
                ball.getSize(),
                topWall.getPosition(),
                topWall.getSize()
            ) || Collider::hasCollision(
                ball.getPosition(),
                ball.getSize(),
                bottomWall.getPosition(),
                bottomWall.getSize()
            );
        }

        bool wasRacketHit() const {
            return Collider::hasCollision(
                ball.getPosition(),
                ball.getSize(),
                bluePlayer.getRacket().getPosition(),
                bluePlayer.getRacket().getSize()
            ) || Collider::hasCollision(
                ball.getPosition(),
                ball.getSize(),
                redPlayer.getRacket().getPosition(),
                redPlayer.getRacket().getSize()
            );
        }
    public:
        static const int SCREEN_WIDTH = 1920;
        static const int SCREEN_HEIGHT = 1080;

        static Game createGame() {
            return Game(
                Player::createBluePlayer(),
                Player::createRedPlayer(),
                Goal::createBlueGoal(),
                Goal::createRedGoal(),
                Wall::createTopWall(),
                Wall::createBottomWall()
            );
        }

        GameState getGameState() const {
            GameState state;
            state.ballPosition.x = ball.getPosition().getX();
            state.ballPosition.y = ball.getPosition().getY();
            state.ballForce.x = ball.getForce().getX();
            state.ballForce.y = ball.getForce().getY();
            state.blueRacketPosition.x = bluePlayer.getRacket().getPosition().getX();
            state.blueRacketPosition.y = bluePlayer.getRacket().getPosition().getY();
            state.redRacketPosition.x = redPlayer.getRacket().getPosition().getX();
            state.redRacketPosition.y = redPlayer.getRacket().getPosition().getY();
            state.score.blueScore = score.getBlueScore();
            state.score.redScore = score.getRedScore();
            return state;
        }

        void tick() {
            redPlayer.setInput(getRedPlayerInput());
            bluePlayer.setInput(getBluePlayerInput());

            redPlayer.moveRacket();
            bluePlayer.moveRacket();

            ball.move();

            if (wasBlueGoal()) {
                score.incrementRedScore();
                resetBall();
            }

            if (wasRedGoal()) {
                score.incrementBlueScore();
                resetBall();
            } 
            if (wasWallHit()) {
                ball.getForceRef().invertY();
            }   
            
            if (wasRacketHit()) {
                ball.getForceRef().invertX();
            }
        }

        int getBluePlayerInput() const {
            return rand() % 3 - 1;
        }

        int getRedPlayerInput() const {
            return rand() % 3 - 1;
        }

        void setPlayerInput(int playerId, int input) {
            Player playerToMove = playerId == 0 ? bluePlayer : redPlayer;
            playerToMove.setInput(0);            
        }

        void startBall() {
            int sx = (rand()%2)*2 - 1;
            int sy = (rand()%2)*2 - 1;
            int yForce = rand() % 10 + 1;
            int xForce = rand() % 20 + 1;
            ball.setForce({xForce * sx, yForce * sy});
        }
};

#endif
