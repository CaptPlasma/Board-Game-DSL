#include "core/evaluator/Game.h"

#include <cmath>
#include <map>

namespace {

const size_t TILES_PER_ROW = 10;

// Argument checks shared by the builtin functions

void requireArgCount(const std::string& function, const std::vector<Value>& args,
                     size_t expected, SourceLocation location) {
    if (args.size() != expected) {
        fail(function + "() takes " + std::to_string(expected) +
             " argument(s) but was given " + std::to_string(args.size()), location);
    }
}

int requireWholeNumber(const std::string& function, const Value& value, SourceLocation location) {
    if (value.type() != Value::Type::Number || value.asNumber() != std::floor(value.asNumber())) {
        fail(function + "() needs a whole number but was given " + value.toString(), location);
    }
    return static_cast<int>(value.asNumber());
}

std::string playerName(const ObjectPtr& player) {
    return "Player " + player->getField("number").toString();
}

bool hasValue(const ObjectPtr& object, const std::string& field) {
    return object->hasField(field) && object->getField(field).type() != Value::Type::Null;
}

// What to call a tile in text: its alias (tiles[12].alias = "Jail") if it has one, else its number.
std::string tileName(const ObjectPtr& tile) {
    if (hasValue(tile, "alias")) return tile->getField("alias").toString();
    return tile->getField("number").toString();
}

// Wraps text in the terminal colour code for tile.color (tiles[12].color = "red").
std::string colored(const ObjectPtr& tile, const std::string& text) {
    static const std::map<std::string, std::string> codes = {
        {"black", "30"}, {"red", "31"}, {"green", "32"}, {"yellow", "33"}, {"brown", "33"},
        {"blue", "34"}, {"magenta", "35"}, {"purple", "35"}, {"cyan", "36"}, {"white", "37"},
    };
    if (!hasValue(tile, "color")) return text;

    std::string color = tile->getField("color").toString();
    auto code = codes.find(color);
    if (code == codes.end()) {
        fail("Tile " + tile->getField("number").toString() + " has unknown color '" + color +
             "'. Use black, red, green, yellow, brown, blue, magenta, purple, cyan or white.");
    }
    return "\033[" + code->second + "m" + text + "\033[0m";
}

}






// Setup

Game::Game(Evaluator& evaluator, Console& console, unsigned randomSeed)
    : evaluator(evaluator), console(console), randomGenerator(randomSeed) {
    settings = std::make_shared<Object>();
    settings->setField("title", Value::string("Untitled Game"));
    settings->setField("min_players", Value::number(1));
    settings->setField("max_players", Value::number(4));

    board = std::make_shared<Object>();
    board->onFieldSet = [this](const std::string& name, const Value& value) {
        if (name == "num_tiles") createTiles(value);
    };

    tiles = std::make_shared<Object>();
    players = std::make_shared<Object>();
    defaultPlayer = std::make_shared<Object>();

    evaluator.defineGlobal("settings", Value::object(settings));
    evaluator.defineGlobal("board", Value::object(board));
    evaluator.defineGlobal("tiles", Value::object(tiles));
    evaluator.defineGlobal("players", Value::object(players));
    evaluator.defineGlobal("default_player", Value::object(defaultPlayer));

    defineBuiltin("advance", [this](const std::vector<Value>& args, SourceLocation loc) { return builtinAdvance(args, loc); });
    defineBuiltin("random",  [this](const std::vector<Value>& args, SourceLocation loc) { return builtinRandom(args, loc); });
    defineBuiltin("print",   [this](const std::vector<Value>& args, SourceLocation) { return builtinPrint(args); });
    defineBuiltin("win", [](const std::vector<Value>& args, SourceLocation loc) -> Value {
        requireArgCount("win", args, 0, loc);
        throw WinSignal{};
    });
    defineBuiltin("endturn", [](const std::vector<Value>& args, SourceLocation loc) -> Value {
        requireArgCount("endturn", args, 0, loc);
        throw EndTurnSignal{};
    });
}

void Game::defineBuiltin(const std::string& name, BuiltinFunction function) {
    evaluator.defineGlobal(name, Value::builtin(std::move(function)));
}

// Called when the program sets board.num_tiles. Replaces any existing tiles,
// so tile settings (tiles[2].on_land = ...) must come after this line.
void Game::createTiles(const Value& count) {
    bool isValid = count.type() == Value::Type::Number
                   && count.asNumber() >= 1
                   && count.asNumber() == std::floor(count.asNumber());
    if (!isValid) {
        fail("board.num_tiles must be a whole number, 1 or more");
    }

    tiles->clearItems();
    for (int number = 1; number <= static_cast<int>(count.asNumber()); number++) {
        ObjectPtr tile = std::make_shared<Object>();
        tile->setField("number", Value::number(number));
        tiles->addItem(Value::object(tile));
    }
}

void Game::createPlayers(int count) {
    players->clearItems();
    for (int number = 1; number <= count; number++) {
        ObjectPtr player = std::make_shared<Object>();
        player->setField("location", tiles->getItem(1));  // everyone starts on tile 1...

        // ...unless default_player says otherwise. Values are copied as they are, so an
        // array (default_player.cards = {}) would be one array shared by every player.
        for (const auto& [name, value] : defaultPlayer->getFields()) {
            player->setField(name, value);
        }
        player->setField("number", Value::number(number));  // set last so it can't be overridden
        players->addItem(Value::object(player));
    }
}

int Game::settingAsInt(const std::string& name) {
    const Value& value = settings->getField(name);
    if (value.type() != Value::Type::Number || value.asNumber() != std::floor(value.asNumber())) {
        fail("settings." + name + " must be a whole number");
    }
    return static_cast<int>(value.asNumber());
}








// Playing

void Game::run(const ProgramASTNode& program) {
    evaluator.execute(program);

    if (tiles->itemCount() == 0) {
        fail("The board has no tiles. Set board.num_tiles first.");
    }
    if (!evaluator.hasGlobal("gameloop") ||
        evaluator.getGlobal("gameloop").type() != Value::Type::Function) {
        fail("The game needs a gameloop, for example: gameloop = func(): ...");
    }

    int minPlayers = settingAsInt("min_players");
    int maxPlayers = settingAsInt("max_players");
    if (minPlayers < 1 || maxPlayers < minPlayers) {
        fail("settings must have 1 <= min_players <= max_players");
    }

    console.print("=== " + settings->getField("title").toString() + " ===");

    int playerCount = minPlayers;
    if (maxPlayers > minPlayers) {
        playerCount = console.askNumber("How many players?", minPlayers, maxPlayers);
    }
    createPlayers(playerCount);

    // Players take turns in order, starting again from player 1 after the last.
    setCurrentPlayer(1);
    while (!takeTurn()) {
        setCurrentPlayer(currentPosition % players->itemCount() + 1);
    }
}

void Game::setCurrentPlayer(size_t position) {
    currentPosition = position;
    currentPlayer = players->getItem(position).asObject();
    evaluator.defineGlobal("current_player", Value::object(currentPlayer));
}

// Runs gameloop once for the current player. Returns true if they won.
bool Game::takeTurn() {
    console.print("");
    showBoard();
    console.print("--- " + playerName(currentPlayer) + "'s turn ---");

    try {
        // Read gameloop fresh each turn in case the program reassigned it.
        evaluator.call(evaluator.getGlobal("gameloop"), {});
    } catch (const EndTurnSignal&) {
        // The turn just ends early. Nothing else to do.
    } catch (const WinSignal&) {
        console.print(playerName(currentPlayer) + " wins!");
        return true;
    }
    return false;
}

// Prints the board as rows of cells. e.g:   [1 P1 P2] [2] [3]
void Game::showBoard() {
    std::string row;
    for (size_t position = 1; position <= tiles->itemCount(); position++) {
        ObjectPtr tile = tiles->getItem(position).asObject();

        std::string cell = "[" + tileName(tile);
        for (size_t i = 1; i <= players->itemCount(); i++) {
            ObjectPtr player = players->getItem(i).asObject();
            if (tileOf(player) == tile) cell += " P" + player->getField("number").toString();
        }
        row += (row.empty() ? "" : " ") + colored(tile, cell + "]");

        if (position % TILES_PER_ROW == 0 || position == tiles->itemCount()) {
            console.print(row);
            row.clear();
        }
    }
}









// Movement

// The tile a player is standing on. The program can set player.location to
// anything, so check it is really a tile.
ObjectPtr Game::tileOf(const ObjectPtr& player) {
    const Value& location = player->getField("location");
    if (location.type() != Value::Type::Object) {
        fail(playerName(player) + "'s location must be a tile, like tiles[3], but was " +
             location.toString());
    }
    return location.asObject();
}

// The tile you reach by stepping forward from tile, or nullptr at the end of the board.
// A tile's next_tile (a tile number) overrides the default.
ObjectPtr Game::nextTile(const ObjectPtr& tile, SourceLocation location) {
    int nextNumber = static_cast<int>(tile->getField("number").asNumber()) + 1;

    if (tile->hasField("next_tile")) {
        nextNumber = requireWholeNumber("next_tile", tile->getField("next_tile"), location);
        if (nextNumber < 1 || nextNumber > static_cast<int>(tiles->itemCount())) {
            fail("next_tile " + std::to_string(nextNumber) + " is not a tile on the board", location);
        }
    }

    if (nextNumber > static_cast<int>(tiles->itemCount())) return nullptr;  // walked off the end
    return tiles->getItem(nextNumber).asObject();
}

// Runs a tile's on_land / on_pass function, if it has one.
void Game::fireTileEvent(const ObjectPtr& tile, const std::string& eventName, SourceLocation location) {
    if (!tile->hasField(eventName)) return;

    const Value& handler = tile->getField(eventName);
    if (handler.type() == Value::Type::Null) return;  // on_land = none means no event

    evaluator.call(handler, {}, location);
}












// Builtin functions

// advance(steps): walks the current player forward one tile at a time.
// Tiles walked over trigger on_pass. The tile they stop on triggers on_land.
// At the end of the board the player stops and any remaining steps are lost.
Value Game::builtinAdvance(const std::vector<Value>& args, SourceLocation location) {
    requireArgCount("advance", args, 1, location);
    int steps = requireWholeNumber("advance", args[0], location);
    if (steps < 0) {
        fail("advance() needs 0 or more steps but was given " + std::to_string(steps), location);
    }
    if (currentPlayer == nullptr) {
        fail("advance() can only be used during a player's turn", location);
    }

    for (int stepsLeft = steps; stepsLeft > 0; stepsLeft--) {
        ObjectPtr next = nextTile(tileOf(currentPlayer), location);
        if (next == nullptr) break;

        currentPlayer->setField("location", Value::object(next));
        if (stepsLeft > 1 && nextTile(next, location) != nullptr) {
            fireTileEvent(next, "on_pass", location);
        }
    }
    if (steps == 0) return Value::null();

    ObjectPtr landed = tileOf(currentPlayer);
    std::string where = hasValue(landed, "alias") ? tileName(landed) : "tile " + tileName(landed);
    console.print(playerName(currentPlayer) + " moves " + std::to_string(steps) + " to " +
                  colored(landed, where));
    fireTileEvent(landed, "on_land", location);
    return Value::null();
}

// random(max) gives 1..max. random(low, high) gives low..high.
Value Game::builtinRandom(const std::vector<Value>& args, SourceLocation location) {
    int low = 1;
    int high = 1;

    if (args.size() == 1) {
        high = requireWholeNumber("random", args[0], location);
    } else if (args.size() == 2) {
        low = requireWholeNumber("random", args[0], location);
        high = requireWholeNumber("random", args[1], location);
    } else {
        fail("random() takes 1 or 2 arguments but was given " + std::to_string(args.size()), location);
    }

    if (low > high) {
        fail("random() needs the first number to be at most the second", location);
    }

    std::uniform_int_distribution<int> distribution(low, high);
    return Value::number(distribution(randomGenerator));
}

Value Game::builtinPrint(const std::vector<Value>& args) {
    std::string line;
    for (size_t i = 0; i < args.size(); i++) {
        if (i > 0) line += " ";
        line += args[i].toString();
    }
    console.print(line);
    return Value::null();
}
