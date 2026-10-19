# Check-in 1

## Brief description of planned DSL:

*What is the high-level purpose of your DSL? What kind of users is it aimed at? What will it enable users to do?*

The DSL enables designers to build dice based board games (Snakes and Ladders, Monopoly, custom games, etc.). Users will be able to create the board, tiles, card decks, and rules. The DSL will be aimed towards beginner level game developers and game designers with a limited knowledge of programming.

*What are the key richer features of your DSL? A rich feature should be more complex than a choice in a set (e.g., the ability to choose between colours for a title is not a “rich” feature). What customisation will each feature enable? Which features can be combined to interact in useful or creative ways?*

Conditionals: if/else conditionals can be used to make effects, modify game state, etc.

Example game mechanics:

Tile effects: when a player lands on a tile, tiles can trigger actions that will affect that player (draw a card, skip turn, move x tiles, etc.), and if/else conditionals can make those effects differ depending on game states.

Ex.: snake and ladders in Snakes and Ladders, prison in Monopoly

Decks and cards: users can create a deck of cards, with each card having its own effect that could be based on conditionals. A card can be immediately used or kept for future use.

Ex.: “get out of jail free”, modifiers, penalties, etc.

Loops: allows a user to loop through players and their attributes

Overrides: tiles and cards can override normal movement rules

Ex.: Requiring two equal dice rolls to leave jail (Monopoly override), traveling to whatever tile you want on the map

Mutable variables allow modifying player values (money, health, etc.)

Function support: allows the grouping of “effects” into one giant effect that can be reused multiple times and in different games

Basic event handling by combining conditionals and functions.

Ex.: Stepping on a snake in Snakes and Ladders results in a sliding down event.

Standard hard codes functions that modify the game state

Ex.: movement, dice rolls, draw a card

All rich features can be utilized with one another

Ex.: a function could be composed of loops, overrides, and conditionals that focus on a specific card

## Plans for collaboration (timing of work, communication, meetings/tools used, etc.)

We communicate over discord. We haven’t set up any rigid schedules for when we work together, choosing to set up meetings whenever we deem one to be necessary. Timing of work will be done according to the roadmap that will be made in check-in 2.


## Important changes/feedback from TA discussion. 
> I know that this is a rough draft of what the DSL would look like, but you could think about modeling all the elements "player", "title", "card", "deck" to a general term, such as an "element" of your board-game DSL. This gives more generality. For example, a player could have pre-defined internal states (money, %luck, n.o houses, list_of_cards_in_hand); a card could have internal states such as: being_held_by, monetary_value. By doing this, you can express your design like this: End-users can perform rich features on the elements and elements' states, whereas the elements are: "player", "title", ... For example: \
Loop can loop through elements and change its internal states. (i.e: loop through players and change their moneys)\
Conditional statements check status of each element (i.e: check if card is being held by a player, a player has more than X money)

## Note any planned follow-up tasks or features still to design.
Roadmap and initial language specification writing on 19th and 20th

## Example snippets of DSL that illustrate each rich feature and interesting interactions

```
title Snakes and Ladders

players max set inf
players min set 1

board main:
  create 100 tiles
  layout fix 10h 10w, reverse by row 2
  tile 10:
    slide(20)
  tile 25:
    slide(15)

slide(dest_tile):
  move to dest_tile

onstart:
  for each player:
    move to board
    move to tile 1
  changeturn player 1 //optional, default player turn is 1

gameloop:
  options:
    “Roll”:
      die = roll_random(1:6)
      advance die
      endturn
```
```
board main:
  tile 1:
  tile 2:
  tile 3:
    effect:
      draw 1 from deck action
  tile 4:
  tile 5:
    effect:
      move to tile 12
    color: brown
  tile 6:
  tile 7:
  ...
  tile 10:
    effect:
      move to tile 3
    color: red
  tile 11:
  tile 12:
    label: “Jail”
    alias: jail
    override movement:
      if player.cards.contains(“get out of jail free”)
        OR movementroll[1] == movementroll[2]:
        move to tile 13
  tile 13:
  tile 14:
  tile 15:
  tile 16:
    effect:
      win

deck action:
  card "get out of jail free":
    effect:
      if player on tile jail:
        move to tile 13
        discard self
  card "advance 3":
    effect:
      move to tile (current tile + 3)

onstart:
  foreach player:
    move to tile 1
  changeturn player default

gameloop:
  movement_rolls = [roll_random(1:6), roll_random(1:6)]
  movement: move to tile (current tile + movementroll.sum)
  changeturn player current + 1
```
```
title: Game of Life

players min set 2
players max set 4

default tile:
  effect:
    draw 1 from deck action

payday():
  current_player.wallet += current_player.career_card.salary

board main:

  tile 1:
    alias: career_start
    effect:
      current_player.career_card = select 1 from draw 2 from deck careers
  create 7 tiles
  tile 9:
    next_tile: tile 19

  tile 10:
    alias: college_start
    effect: none
  create 7 tiles
  tile 18:
    alias: stop_college_job
    effect:
      current_player.career_card = select 1 from draw 2 from deck college_careers
      do_turn()
    next_tile: tile 19
  
  create 8 tiles

  tile 27:
    alias: stop_get_married
    effect:
      choose “Yes” “No”:
        case “Yes”:
          next_tile: tile 28
        case “No”:
          next_tile: tile 36
      foreach player p:
        if p == current_player:
          continue
        roll_value = roll(“red”, “black”)
        if roll_value = “red”:
          p.wallet -= 50
          current_player.wallet += 50
        else: 
          p.wallet -= 100
          current_player.wallet += 100
      do_turn()

  …

  tile 100:
    alias: retire
    effect:
      current_player.wallet += 1000 - 250 * retirement.player_count
      move to tile 101

  tile 101:
    alias: retirement
    effect:
      override player_turn:
        none

onstart:
  foreach player:
    player.wallet = 0
    player.career_card = none
    choose “Career” “College”:
      case “Career”:
        move to tile career_start
      case “College”:
        move to tile college_start

gameloop:
  player_turn: do_turn()

do_turn():
  movement_roll = roll(1:10)
  advance min(movement_roll, min_pos_dist(stop_get_married, ...))
```  
```
Title Mini Monopoly

Players max 4
Players min 2

Board:
  Tile 1:
    Name: Start
  Tile 2:
    Name: Taipei
    Rent: 10
    Owner: None
    House: 0
  Tile 3:
    Name: Green Card
  Tile 4:
    Name: Warsaw
    Rent: 15
    Owner: None
    House: 0
  Tile 5:
    Name: Income Tax
  Tile 6:
    Name: Maldives
    Rent: 100
    Owner: None
    House: 0
  Tile 7:
    Name: Bern
    Rent: 20
    Owner: None
    House: 0
  Tile 8:
    Name: Yellow Card
  Tile 9:
    Name: Ankara
    Rent: 25
    Owner: None
    House: 0
  Tile 10:
    Name: Riyadh
    Rent: 30
    Owner: None
    House: 0
  Tile 11:
    Name: Jail
  Tile 12:
    Name: Amsterdam
    Rent: 35
    Owner: None
    House: 0
  Tile 13:
    Name: Fiji
    Rent: 100
    Owner: None
  House: 0
  Tile 14:
    Name: Jakarta
    Rent: 40
    Owner: None
    House: 0
  Tile 15:
    Name: Madrid
    Rent: 45
    Owner: None
    House: 0
  Tile 16:
    Name: Hawaii
    Rent: 100
    Owner: None
    House: 0
  Tile 17:
    Name: Mexico City
    Rent: 50
    Owner: None
    House: 0
  Tile 18:
    Name: Community Chest
  Tile 19:
    Name: Sydney
    Rent: 55
    Owner: None
    House: 0
  Tile 20:
    Name: Seoul
    Rent: 60
    Owner: None
    House: 0
 
Start:
  For each Player:
    Player.Wallet = 300
    
Gameloop:
  For each Player:
    diceRoll = Turn(input_number(“Dice Roll Preference”)))

    if(Player.Position.Tile.Name is “Jail”):
      if(diceRoll != 12):
        break loop

    Player.Position += diceRoll

    if(Player.Position - diceRoll < 0):
      Player.Wallet += 50

    if(Player.Position.Tile.Name is “Jail”):
      break loop

    if(Player.Position.Tile.Name is “Yellow Card”):
      take(Yellow Card)
      break loop

    if(Player.Position.Tile.Name is “Green Card”):
      take(Green Card)
      break loop

    Player.Position.Tile.Name is Jail
        
    if(Player.Position.Tile.Owner is None):
      house = input_number(“How many houses do you want to buy (0-3)?”)
      Player.Wallet -= house* Player.Position.Tile.Rent
      Player.Position.Tile.House += house

    if(Player.Position.Tile.Owner is Player.Name):
      house = input_number(“How many houses do you want to buy (1 - {3 - Player.Position.Tile.House})?”)
      Player.Wallet -= house* Player.Position.Tile.Rent
      Player.Position.Tile.House += house

    if(Player.Position.Tile.Owner is not Player.Name):
      Player.Wallet -= house* Player.Position.Tile.Rent

  For each Player:
    if Player.Wallet < 0:
      eliminate(Player)


Turn(number):
  Roll = round(number - random(2,12)/6)
  Dice = Show(Roll)
  return Roll
```

# Check-in 2

## Planned division of main responsibilities between team members, considering how to enable working in parallel as much as possible.

*Consider the following points:*

*Modular design for the software system: what is the input, output of each component? Who is responsible for each component? Do you want to be jointly responsible for some components?*

+ Spec as shown below
+ Header files to be completed earlier (according to timeline)
+ Allows for relying on header file of previous step
+ Components will have one member take ownership with others helping where available

*What is the data at each interface point? Are there invariants over the data other than the class structure?*

+ As shown in spec below

*How will you be able to build component X independently? Can you write tests for component X independently of its dependent components?*

+ Spec as shown below
+ Header files to be completed earlier (according to timeline)
+ Allows for relying on header file of previous step

*Who will be responsible for writing which tests, and when (will the same people write the tests as the code)?*

+ Everyone is responsible for writing tests for their own code
+ If help is needed, other group members will pitch in

*Are there design or other project tasks (possibly including team management), other than these components, that need to be assigned/completed?*

+ Front-end: add in this document
+ User studies
+ Documentation
+ CLI (for first user study)
+ Final showcase video
+ Fleshed out example board games

*Roadmap/timeline(s) for what should be done when, and how you will synchronise/check-in with each other to make sure progress is on-track. Talk clearly with your team members about your expectations for communication and progress, and what you will do as a team if someone falls behind.*

*Summary of progress so far.*

[Roadmap](https://mermaid.ai/live/edit#pako:eNqFkk-L2zAQxb-KmHM2a0lWHJtSKJsu7aGXNrRQfNFas4lYWzKSvGwb8t0rbf7gxIH6JI3nvfm9QTtorEKoIOgOW22wNiR-QYcWyfqi9s0aUt4zSiry3UrVyZ40tutbDBhLK_2qvY4t9pk49L01Xj_pVgeN_qD_hSrpOfnw5D6S9SfysMXm5U4bwqL-C0qFzp8tD5pHp5NGHDQjwWo4dqwHTB1ltPhq4jTZEp0cOjRBhgQ0gjx1BPTBj398fpPpfFF71M4H8hqhjrGUbYap7Tgcz6bheLT6EaQLZPDoiA-DOq8kxaPZfcau8vGU74zg7GBUAhgb3JifnIopQJ4AsLHR4xRmuuSkLa8o8iPFUXwbw6doqC4oaD6lEP8zGm3-p1ZoSd9K42-j0sUVqjg8CJjBxmkFVXADzqBD18l0hV2S1xC28V3UUMWjku6lhtrso6aX5re13UkW-TZbqJ5l6-Nt6JUMuNJy42R3rjo08bk-xCQBKiry4t0Fqh28QXVXsPmSCiZyRmnORLGcwR-oeL6YFyIvKec8y4ol3c_g7_vcbF7yklJaspJlCyEo3f8D9ZQjJw)

*Division of Responsibilities (for check-in 3)*

| Person | Primary Component | Secondary / Rebalancing Tasks | Target Workload
|--|--|--|--|
| Team Member A | Tokenizer (10%) | Language Spec & Example Games: Write user-facing documentation. Defines language syntax rules and writes 2–3 complete sample DSL files for target board games. | ~20% |
| Team Member C | Parser (25%) | Grammar & Syntax Errors: Owns context-free grammar logic, operator precedence, and friendly syntax error messaging. | ~20%|
| CaptPlasma | AST Converter (15%) | CLI Driver & Test Harness: Builds the command-line runner, test runner infrastructure, and AST visualization tools. | ~20%|
| Team Member D | Static Checker (25%) | Type & Scope Engine: Builds symbol tables, type validation rules, and checks for illegal game states before execution. | ~20% |
| Team Member B | Evaluator (25%) | Runtime Engine & State Machine: Manages interactive player inputs, turn-by-turn state mutations, and win/loss rules. | ~20% |

## Rough Spec
See [internal spec document](https://docs.google.com/document/d/1K6O0VVc-3g2EG2VCyUbIu6HIbC14SbFd9iUeAJXoH5g/edit?usp=sharing)

# Check-in 3
## User Study

*User study subject: *

*Explain a mockup of your concrete language design (as used for your first user study), including descriptions of both the syntax and what is meant to happen.*
*Include the example snippets you used in your user study, and their outputs.*

*Notes about your first user study.*
*What did they find easy/difficult?*

*What did you learn from your user(s)?*

*Is there anything you would have done differently? Can this be done for your final user study?*

### Example snippet: roll_doubles ("examples/roll_doubles")
To run the program in the terminal, do <code> cmake --build build</code> and then<code>./build/cli.exe</code>. Insert the code snippet.

### User study: 
#### Subject 1: a user with basic coding experience in high school

What the subject found easy:

* Following the example to create the desired game (effectively a copy of snakes_and_ladders_s)

What the subject found difficult:

* Understanding early documentation

  * what comparison operators do (specifically == and the difference between it and =)

  * understanding function definitions and calls

What we learned:

* Documentation is vital for helping users understand the language, so we wrote more detailed documentation shortly after this user study session.

* Based on the current grammar, our target audience is closer to that of Ren'Py (a Python-based visual novel engine) than to that of Scratch.

What we could have done differently:

* Provide a build with far fewer bugs

* Provide clearer documentation

* Add more functionality to allow the creation of more advanced games

* Add syntactic sugar to make language easier to read and write for inexperienced programmers

These are all things that can be done for our next user study.

## Progress Check-in
*What changes to your language design have you made so far, or are considering?*

* So far, we have made the DSL closer to a general-purpose programming language, i.e., its style closer to Python than to Scratch. Blocks are now defined by indentation, values are assigned with =, game objects are accessed with dot notation.
* We are also considering reducing our workload by cutting some of the planned features. Elements such as cards, dice types, a fancy graphical interface, and unique character abilities are now treated as stretch goals, which we will implement only if time permits. 

*How does this affect the example snippets you include here?*

- The example snippets have been rewritten to follow the new syntax. Earlier drafts used the following syntax:

```
board:
  num_tiles: 16
tiles[2]:
  on_land:
    set current_player.location to tiles[7]
```

- The same logic is now written as ordinary assignments and functions:
```
board.num_tiles = 16
tiles[2].on_land = func():
  current_player.location = tiles[7]
```

- The snippets are therefore shorter and more consistent, since one assignment rule now covers both configuration and game logic. 

*Any changes to your project timeline/plan that you need to make?*

- At this time, we do not need to make any changes to our timeline.

*Are there new tests you can write now, based on your current project status?*

- Yes. Every component now has an initial implementation such that we can run the snakes and ladders example program. Therefore we can write both unit tests and integration tests. We currently have unit tests for the tokenizer, parser, AST, static checker, and evaluator, as well as integration tests that run complete example programs through the whole pipeline. 

- However, the tests we have made are not yet exhaustive due to limited time, so our next step is to extend them with more edge cases and with tests for each new language feature as it is added.

*How can your snippets be made into unit tests, and for which component(s)?*

- Each snippet becomes a test by running it through one component and comparing the result with the expected output:

- Tokenizer: the snippet is converted into a list of token types, which is compared with the expected list.

- Parser and AST: the token list is parsed, and the resulting abstract syntax tree is compared with the expected structure (?).

- Static checker: each snippet can be checked for errors, the errors given can give us feadback on the current static checker implementations and see if any errors are not flagged, or if incorrect errors are flagged.

(?)

*What about planned error handling in your components? Tests for these?*

- Each component reports errors with the line and column where they occur. The tokenizer does not stop at the first error. Instead, it emits an error token, which is passed to the parser, and continues so that all errors in the file can be reported. ... (?)

# Check-in 4
## Status of implementation

*Component-wise progress*
- Our tokenizer and ast modules currently support all of our intended functionality. The parser, static checker, and evaluator do not currently support options, loops, and breaks.
- We are planning to have a functioning frontend (with textbox, error output display, and output display) by the end of the long weekend. Work will start on the weekend.

*Which tests are passing, and which not?*
- All our tests are working. This includes tokenizer/ast integration tests, as well as unit tests for our tokenizer, ast, and evaluator modules.

*Which extra tests still need to be written/made?*
- Once we implement loop support in the evaluator module, we will need to add unit tests for the additional functionality, as well as integration and end-to-end tests
- We are still missing edge case tests and more complex unit tests for most modules


## Plans for final user study.

*Are there any major differences from the previous one? If so, what are the reasons?*
- We will have at least 2 subjects for the next user study compared to one.
- For our final user study, participants will interact with the DSL through a front-end interface instead of the command line. Hopefully the front end will provide more intuitive elements for writing, running, and viewing the results of a program. 
- We will also provide improved documentation which will allow participants to work more independently and give us clearer feedback on the language design itself.
- We will have a main task that will be the same for both users and side tasks that may be different for things we want to A/B test


*Make sure to find suitable users (different from the first study!)*

## Planned timeline for the remaining days.
*Plans for integration/end-to-end testing*
- We currently have integration tests testing the tokenizer and ast modules
- For end-to-end testing, our current approach is to manually test it as opposed to having to create more testing architecture to support end-to-end testing

*Be sure to test for smooth error-handling (as well as expected results working)*
*Make sure to schedule some time for bug-fixing!*
- For bug fixing, so far we are just fixing bugs on the go as soon as we find them.

# Check-in 5

### User study: 
#### Subject 2: a user with Python and R coding experience in high school

What the subject found easy:

* Following the example to create the task (roll_doubles_2)
* Reading the documentation and finding functions to do a particular job
* Recognizing errors and finding their location

What the subject found difficult:

* Some exceptions that is from the source file and not from their code is harder to debug because there is no location. 
e.g., `DSL Error: Parser.cpp placeLtrNodeByPrecedence found unexpected node`, 
which turns out to be curly quotes in the codeinstead of straight quotes
* There are some inconsistencies, where the static checker wwarns a function is not possible even when the evaluator permits it.
e.g., When we try to add number and string together (String interpolation), the static checker shows warning,
`Can't do arithmetic operations with string and number [Ln 14, Col 25]`

What we learned:

* Tutorial would be good for helping users to start quickly and more efficiently, especially if their language experience is close to the DSL, i.e., python. Therefore, we wrote a tutorial section for the documentation.


What we could have done differently:

* Provide a GUI so user can see the gamestate easier.
* Provide a release package so user can write code more conveniently without having to deal with compiling the build.

## Status of user study (should be completed this week at the latest)
*If you've done it, what were the findings? Did it go smoothly?*
- Getting started is a bit tough, but after the user knows what the objective is, it went much smoother compared to our first one. 

*What are the key elements of feedback you've learned from it?*
- Not much feedback other than the GUI and release package as written above, quality of life updates.

## Are there any last changes to your design, implementation or tests?
- We do not plan any major changes. Remaining changes will be minor and optional, made if time permits.
- Optional (According to the TA) improvements include a GUI output, a release package, online multiplayer

*What will these improvements enable?*
- A GUI will show the board, player positions, and choices visually instead of as text, making the game state easier to follow.
- A release package will let people run the DSL without building it from source.
- Online multiplayer, a stretch goal, will let players play from separate machines instead of sharing one.

## Plans for final video (possible draft version). 
*Who is responsible for the rest?*
- We have not planned on who will be making the final video yet.

*Make sure to check it for length, working sound etc.*

## Planned timeline for the remaining days.
*What is there left to do?*
- GUI / actual board output
- Loop and options implementation

*If you want to, you can feel free to submit early (before the break)!*
