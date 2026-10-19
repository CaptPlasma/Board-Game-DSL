#ifndef GAME_H
#define GAME_H

#include <random>
#include <string>
#include <vector>

#include "core/ast/ASTNode.h"
#include "core/evaluator/Console.h"
#include "core/evaluator/Evaluator.h"
#include "core/evaluator/Value.h"


// Turns a DSL program into a playable text game.

// Creates the following global variables:
//   settings        settings.title, settings.min_players, settings.max_players
//   board           board.num_tiles (setting it creates the tiles)
//   tiles           tiles[1] ... tiles[n]; each tile may have on_land, on_pass, next_tile,
//                   alias (shown instead of its number) and color (e.g. "red", for the board display)
//   players         players[1] ... players[n]; each has .number and .location
//   current_player  whose turn it is
//   default_player  fields set on it (default_player.money = 100) are copied to
//                   every player when the game starts; default_player.location
//                   replaces the usual starting tile, tiles[1]

// Creates the following builtin functions:
//   advance(steps)               move current_player forward
//   random(max) / random(a, b)   random whole number
//   win()                        current_player wins; the game ends
//   endturn()                    stop this turn now
//   print(a, b, ...)             print values on one line

// The program must define:
//   gameloop = func(): ...       runs once per turn

// The Game must stay alive as long as the Evaluator can call its builtins.

class Game {
public:
    Game(Evaluator& evaluator, Console& console, unsigned randomSeed);

    // Runs the program's top-level code, then plays the game until someone wins.
    void run(const ProgramASTNode& program);

private:
    // Setup
    void createTiles(const Value& count);
    void createPlayers(int count);
    int settingAsInt(const std::string& name);

    // Playing
    void setCurrentPlayer(size_t position);
    bool takeTurn();   // runs one turn; returns true if the player won
    void showBoard();

    // Movement
    ObjectPtr tileOf(const ObjectPtr& player);
    ObjectPtr nextTile(const ObjectPtr& tile, SourceLocation location);
    void fireTileEvent(const ObjectPtr& tile, const std::string& eventName, SourceLocation location);

    // Builtin functions
    void defineBuiltin(const std::string& name, BuiltinFunction function);
    Value builtinAdvance(const std::vector<Value>& args, SourceLocation location);
    Value builtinRandom(const std::vector<Value>& args, SourceLocation location);
    Value builtinPrint(const std::vector<Value>& args);

    Evaluator& evaluator;
    Console& console;
    std::mt19937 randomGenerator;

    ObjectPtr settings;
    ObjectPtr board;
    ObjectPtr tiles;
    ObjectPtr players;
    ObjectPtr defaultPlayer;
    ObjectPtr currentPlayer;    // nullptr until the game starts
    size_t currentPosition = 0;  // currentPlayer's position in `players`
};

#endif
