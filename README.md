# Monopoly Rules Engine

A **C++17 terminal game for 2–4 players** sharing one keyboard. I built the rules engine, the colour-coded board, and a regression suite that checks what happens to cash and property as players buy, trade, build, and go bankrupt.

[View the project on yazeed.ca](https://www.yazeed.ca/games/monopoly) · [Explore the game loop](src/private/main.cpp#L297) · [Read the rule tests](tests/rules_tests.cpp)

![Four-player terminal game with pawn A on Kentucky Avenue, balances and deeds on the right, and an $18 rent payment below the board.](docs/screenshots/monopoly-terminal.webp)

*Player 1’s pawn, A, has landed on Kentucky Avenue (KY). Player 3 owns the deed. The $18 rent payment leaves Player 1 with $504.*

## How a game works

Each player starts with **$1,500**. At setup, players can choose a house rule that puts taxes and fines into a Free Parking pot. The last player still in the game wins.

| Turn menu | What happens |
| --- | --- |
| `1` Roll | Move the pawn and resolve the space. An unowned property can be bought or sent to auction. Other spaces can trigger rent, taxes, or a card draw. |
| `2` Manage Assets | Build or sell houses and hotels, mortgage a deed, or pay off a mortgage before rolling. |
| `3` Trade | Offer another player a combination of cash, deeds, and Get Out of Jail Free cards. Both sides of the trade take effect together. |

Rolling doubles earns another turn unless the player goes to jail. Three consecutive doubles send the player directly to jail.

### Reading the board

![Close-up of the 40-space terminal board showing colour groups, green house markers, and red HH hotel markers.](docs/screenshots/monopoly-board.webp)

The 40 spaces run around the edge. Property colours identify sets. Green dots count houses, and `HH` marks a hotel. The bank has **32 houses and 12 hotels**, so a player can have enough cash to build and still have to wait for stock.

## A rule worth testing

What happens when a player owes **$150** but has only **$10** in cash?

In [this regression test](tests/rules_tests.cpp#L360), the player owns Boardwalk. The engine keeps the debt open while the player mortgages it for **$200**. After paying the creditor, the player has **$60** left and stays in the game.

If the player goes bankrupt, [the settlement logic](src/private/GameContext.cpp#L220) distinguishes between two creditors. Another player receives the deeds directly. The bank queues seized deeds for auction.

## Engineering skills

| Skill | How I applied it |
| --- | --- |
| Object-oriented C++ | Implemented nine tile types behind the [`Tile` interface](src/public/Tile.h). Streets, railroads, and utilities each resolve their own landing rules. |
| State modelling | Used [scoped enums](src/public/State.h) to distinguish turn phases, tile actions, trade outcomes, and payment states. [`GameContext`](src/public/GameContext.h) holds the shared board, players, dice, and decks. |
| Data-driven design | Wrote a [board loader](src/private/Board.cpp#L97) that reads property names, prices, rent schedules, and colours from a text file and reports an incomplete board. |
| Transaction validation | [Checked both sides of a trade](src/private/GameContext.cpp#L739) before transferring anything, including whether each player can cover interest on incoming mortgages. |
| Regression testing | Wrote 32 test cases against the public API, including [hotel shortages](tests/rules_tests.cpp#L223), [failed trades](tests/rules_tests.cpp#L643), and [turn order after elimination](tests/rules_tests.cpp#L820). |

## Build and test

> [!IMPORTANT]
> This repository contains the source and tests. Both executables compile from a fresh clone, but running them requires `src/assets/default-board.txt`, which is not included. The tests expect the original board layout and prices.

From the repository root, use Bash and a C++17 compiler. The commands below use GCC and require no Makefile or third-party test framework.

```bash
g++ -std=c++17 -Isrc/public src/private/*.cpp -o monopoly

g++ -std=c++17 -Isrc/public tests/rules_tests.cpp \
  $(find src/private -name '*.cpp' ! -name main.cpp) -o rules_tests
```

With the board file in place, run `./monopoly` in a wide terminal that supports ANSI colours, or run `./rules_tests` to check the engine.

**Verified with GCC 15.2 and the original board file** — 349 checks, 0 failures.
