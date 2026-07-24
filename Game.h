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
#include "config.h" 
#include "interfaces/Printable.h"
#include <cstdlib>
#include <cstdint>
#include <iostream>

struct PositionStruct
{
    int x;
    int y;
};

struct ForceStruct
{
    int x;
    int y;
};

struct ScoreStruct
{
    int blueScore;
    int redScore;
};

struct GameState
{
    uint32_t tick;
    PositionStruct ballPosition;
    ForceStruct ballForce;
    PositionStruct blueRacketPosition;
    PositionStruct redRacketPosition;
    ScoreStruct score;
    uint8_t gameStatus;
};

enum class GameStatus : uint8_t
{
    WAITING_PLAYERS,
    COUNTDOWN,
    PLAYING,
    PAUSED,
    GAME_OVER
};

class Game : public Printable
{
private:
    Player bluePlayer;
    Player redPlayer;
    Ball ball{};
    Goal blueGoal;
    Goal redGoal;
    Wall topWall;
    Wall bottomWall;
    Score score{};
    uint32_t tickCount = 0;
    GameStatus status = GameStatus::WAITING_PLAYERS;
    uint32_t tickCountdownStart = 0;
    Game(
        const Player &bp,
        const Player &rp,
        const Goal &bg,
        const Goal &rg,
        const Wall &tw,
        const Wall &bw) : bluePlayer(bp),
                          redPlayer(rp),
                          blueGoal(bg),
                          redGoal(rg),
                          topWall(tw),
                          bottomWall(bw) {}

    void resetBall()
    {
        ball.resetPosition();

        if (isGameOver())
        {
            status = GameStatus::GAME_OVER;
        }
        else
        {
            status = GameStatus::COUNTDOWN;
            tickCountdownStart = tickCount;
        }
    }

    bool isGameOver() const
    {
        return score.getBlueScore() >= config::WINNING_SCORE || score.getRedScore() >= config::WINNING_SCORE;
    }

    bool canStartGame() const
    {
        return bluePlayer.isConnected() && redPlayer.isConnected();
    }

    bool wasBlueGoal() const
    {
        return Collider::hasCollision(
            ball.getPosition(),
            ball.getSize(),
            blueGoal.getPosition(),
            blueGoal.getSize());
    }

    bool wasRedGoal() const
    {
        return Collider::hasCollision(
            ball.getPosition(),
            ball.getSize(),
            redGoal.getPosition(),
            redGoal.getSize());
    }

    bool wasWallHit() const
    {
        return Collider::hasCollision(
                   ball.getPosition(),
                   ball.getSize(),
                   topWall.getPosition(),
                   topWall.getSize()) ||
               Collider::hasCollision(
                   ball.getPosition(),
                   ball.getSize(),
                   bottomWall.getPosition(),
                   bottomWall.getSize());
    }

    bool wasRacketHit() const
    {
        return Collider::hasCollision(
                   ball.getPosition(),
                   ball.getSize(),
                   bluePlayer.getRacket().getPosition(),
                   bluePlayer.getRacket().getSize()) ||
               Collider::hasCollision(
                   ball.getPosition(),
                   ball.getSize(),
                   redPlayer.getRacket().getPosition(),
                   redPlayer.getRacket().getSize());
    }

public:
    static Game createGame()
    {
        return Game(
            Player::createBluePlayer(),
            Player::createRedPlayer(),
            Goal::createBlueGoal(),
            Goal::createRedGoal(),
            Wall::createTopWall(),
            Wall::createBottomWall());
    }

    GameState getGameState() const
    {
        GameState state;
        state.tick = tickCount;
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
        state.gameStatus = static_cast<uint8_t>(status);
        return state;
    }

    void tick()
    {
        switch (status)
        {
        case GameStatus::WAITING_PLAYERS:
            // Player ainda não entraram
            break;
        case GameStatus::COUNTDOWN:
            if (tickCount - tickCountdownStart >= config::TICKS_PER_SECOND * 3)
            {
                status = GameStatus::PLAYING;
                startBall();
            }
            break;
        case GameStatus::PLAYING:
            updateGame();
            break;
        case GameStatus::PAUSED:
            // Handle paused state
            break;
        case GameStatus::GAME_OVER:
            // Handle game over state
            break;
        }
        tickCount++;
    }

    void updateGame()
    {
        redPlayer.moveRacket();
        bluePlayer.moveRacket();

        ball.move();

        if (wasBlueGoal())
        {
            score.incrementRedScore();
            resetBall();
        }

        if (wasRedGoal())
        {
            score.incrementBlueScore();
            resetBall();
        }
        if (wasWallHit())
        {
            ball.getForceRef().invertY();
        }

        if (wasRacketHit())
        {
            ball.getForceRef().invertX();
        }
    }

    void setPlayerInput(int playerId, int input)
    {
        if (playerId < 0 || playerId > 1)
        {
            return;
        }

        Player &playerToMove = playerId == 0 ? bluePlayer : redPlayer;
        playerToMove.setInput(input);
    }

    void startBall()
    {
        int sx = (rand() % 2) * 2 - 1;
        int sy = (rand() % 2) * 2 - 1;
        int yForce = rand() % 10 + 1;
        int xForce = rand() % 20 + 1;
        ball.setForce({xForce * sx, yForce * sy});
    }

    void print() const override
    {
        {
            std::cout << "================================" << std::endl;
            std::cout << "Tick: " << tickCount << std::endl;
            std::cout << "Ball Position: (" << ball.getPosition().getX() << ", " << ball.getPosition().getY() << ")" << std::endl;
            std::cout << "Ball Force: (" << ball.getForce().getX() << ", " << ball.getForce().getY() << ")" << std::endl;
            std::cout << "Blue Racket Position: (" << bluePlayer.getRacket().getPosition().getX() << ", " << bluePlayer.getRacket().getPosition().getY() << ")" << std::endl;
            std::cout << "Red Racket Position: (" << redPlayer.getRacket().getPosition().getX() << ", " << redPlayer.getRacket().getPosition().getY() << ")" << std::endl;
            std::cout << "Score - Blue: " << score.getBlueScore() << ", Red: " << score.getRedScore() << std::endl;
        }
    }

    void startCountdown()
    {
        status = GameStatus::COUNTDOWN;
        tickCountdownStart = tickCount;
    }

    int getPlayerSlot()
    {
        if (bluePlayer.isConnected() && redPlayer.isConnected())
        {
            return -1;
        }

        int id = -1;

        if (!bluePlayer.isConnected())
        {
            id = 0;
            bluePlayer.setConnected(true);
        }
        else
        {
            redPlayer.setConnected(true);
            id = 1;
        }

        if (canStartGame())
        {
            startCountdown();
        }

        return id;
    }

    void setPlayerDisconnected(int playerId)
    {
        if (playerId == 0)
        {
            bluePlayer.setConnected(false);
        }
        else if (playerId == 1)
        {
            redPlayer.setConnected(false);
        }
        else
        {
            return;
        }

        status = GameStatus::WAITING_PLAYERS;
    }

    void pausePressed(int playerId)
    {
        if (playerId < 0 || playerId > 1)
        {
            return;
        }

        if (status == GameStatus::PLAYING)
        {
            status = GameStatus::PAUSED;
        }
        else if (status == GameStatus::PAUSED)
        {
            status = GameStatus::PLAYING;
        }
    }

    int getTickCount() const
    {
        return tickCount;
    }
};

#endif
