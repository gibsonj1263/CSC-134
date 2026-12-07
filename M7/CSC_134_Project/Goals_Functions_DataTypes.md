# The Greenhouse Escape

## Goal

Find the gate key, return to the Entrance Hall, unlock the courtyard gate, and enter the Courtyard to escape. The note in the Library provides a clue to the key's location.

## Rooms

| Room | Description | Exits and notable details |
| --- | --- | --- |
| Entrance Hall | A quiet hall with portraits watching every move. | North leads to the Library, south to the Greenhouse, east to the locked Courtyard, and west to the Dungeon. A sign says the courtyard gate requires a key. |
| Greenhouse | Warm sunlight shines on rows of plants beside a red pot, a blue pot, and a cracked clay pot. | South of the Entrance Hall; north returns there. The gate key is in the cracked clay pot. The red and blue pots are empty. |
| Library | Tall shelves hold old books beneath a brass reading lamp. | North of the Entrance Hall; south returns there. Searching the shelf or shelves reveals a note that can be taken and read. |
| Courtyard | The locked gate to freedom stands before you. | East of the Entrance Hall; west returns there. The player can enter only after unlocking the gate. Entering after unlocking it wins the game. |
| Dungeon | Cold, damp stone walls have rusted rings; an old wooden lever protrudes beside a dark crack in the floor. | West of the Entrance Hall; east returns there. Using the lever opens a pit and traps the player. |

## Items and Interactions

- **Gate key:** Search `red pot`, `blue pot`, or `cracked pot` in the Greenhouse. The first two pots are empty; the key is in the cracked clay pot. Collect it with `take key` and use `unlock gate` from the Entrance Hall.
- **Note:** Search `shelf` or `shelves` in the Library to find it. Collect it with `take note`; `read note` or `use note` displays its clue: “The gate key was hidden where the plants grow.” The note appears in the inventory after it is taken.
- **Dungeon lever:** `use lever` in the Dungeon triggers the pit trap. The `read` command cannot activate the lever.

## Commands

| Command | Behavior |
| --- | --- |
| `north/n`, `east/e`, `south/s`, `west/w` | Move through an available exit. The east exit from the Entrance Hall is blocked until the gate is unlocked. |
| `search red pot`, `search blue pot`, `search cracked pot` | Search a particular Greenhouse pot. |
| `search shelf` or `search shelves` | Search the Library shelves for the note. |
| `take key`, `take note` | Collect a discovered item. |
| `read note`, `use note` | Read the note if it is in inventory. |
| `unlock gate` | Unlock the courtyard gate from the Entrance Hall if carrying the key. |
| `use lever` | Trigger the Dungeon trap. |
| `inventory/i` | Display carried items. |
| `help/h` | Display the command list. |
| `quit/q` | End the current game without escaping. |

## Endings

- **Escape:** After the gate is unlocked, entering the Courtyard prints the escape ending.
- **Dungeon trap:** Using the lever in the Dungeon drops the player into a pit and prints that they are trapped forever.
- **Unfinished:** Quitting with `quit` or `q`, or reaching the end of input before escaping, prints the unfinished ending.
- **Replay:** After an ending, the player can enter `yes/y` to start a fresh game or `no/n` to exit. Invalid responses prompt again.

## Functions

| Function | Purpose |
| --- | --- |
| `showHelp()` | Prints the available movement and action commands. |
| `takeItem(const string& itemName, int currentRoom, bool keyFound, bool noteFound, bool& hasKey, bool& keyTaken, bool& hasNote)` | Validates and collects the gate key or note, updating item state. |
| `unlockGate(const string& target, int currentRoom, bool hasKey, bool& gateUnlocked)` | Checks the target, player location, and key possession before unlocking the gate. |
| `showInventory(bool hasKey, bool hasNote)` | Displays the carried key and note, separated by a comma when both are held. |
| `playGame()` | Initializes a fresh session, sets up the rooms and connections, runs the game loop, dispatches actions, and prints the ending. |
| `main()` | Repeats game sessions according to the player's replay choice and exits after `no/n` or end of input. |

## Data Types and Structures

- **`void`:** Return type for action and game-session functions that perform work without returning a value.
- **Enumerations:** `Direction` names the four compass directions and includes `NUM_DIRECTIONS`. `Room` names the five rooms and includes `NUM_ROOMS`. `Item` defines `GATE_KEY` and `NUM_ITEMS`.
- **`int`:** Used for enum-indexed room and direction values, including `currentRoom`, loop indexes, and the `connections` table. A connection value of `-1` means there is no exit in that direction.
- **`bool`:** Tracks session state (`gameRunning`, `escaped`, `trapped`), gate/key state (`hasKey`, `gateUnlocked`, `keyTaken`, `keyFound`), searched pots (`searchedRedPot`, `searchedBluePot`, `searchedCrackedPot`), note state (`noteFound`, `hasNote`), replay state (`playAgain`, `validChoice`), and local control flags (`hasExits`, `isDirection`).
- **`char`:** Used while converting command text to lowercase.
- **`string` (`std::string`):** Stores direction names, room names and descriptions, input lines, parsed commands, item names, and replay choices.
- **`istringstream` (`std::istringstream`):** Parses a command and its arguments from a single input line.
- **Arrays:** `DIRECTION_NAMES`, `roomNames`, and `roomDescriptions` are arrays. `connections` is a two-dimensional integer array indexed by room and direction.
- **References and `const`:** `takeItem` and `unlockGate` receive references for state they may update, and `const` references for input strings that they only read.
- **Replay loop:** `playGame()` keeps all session state local, so starting another session resets the room, items, gate, pot searches, and ending state.
