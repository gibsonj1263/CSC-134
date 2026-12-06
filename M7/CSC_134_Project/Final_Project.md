# The Greenhouse Escape

## Goal

Find the gate key in the Greenhouse, return to the Entrance Hall, unlock the gate, and enter the Courtyard to escape.

## Rooms

| Room | Description | Exits and notable details |
| --- | --- | --- |
| Entrance Hall | A quiet hall with portraits watching every move. | North to the Library, east to the Courtyard, and south to the Greenhouse. A sign points east to the courtyard gate. |
| Greenhouse | Warm sunlight shines on rows of plants and dusty pots. | North to the Entrance Hall. The gate key is beneath a red flowerpot until collected. |
| Library | Tall shelves hold old books beneath a brass reading lamp. | South to the Entrance Hall. A note hints that the key is where the plants grow. |
| Courtyard | The locked gate to freedom stands before you. | West to the Entrance Hall. The player can enter from the Entrance Hall only after unlocking the gate. |

## Item

- **Gate key:** Found in the Greenhouse and collected with `take key`. It is required to unlock the gate from the Entrance Hall with `unlock gate`.

## Endings

- **Escape:** After the gate is unlocked, entering the Courtyard ends the game with the message: “The gate swings open. You step into the sunlight - you escaped!”
- **Unfinished:** Quitting with `quit` or `q`, or reaching the end of input before escaping, ends the game with: “You leave the greenhouse adventure unfinished.”

## Functions

| Function | Purpose |
| --- | --- |
| `showHelp()` | Prints the available commands. |
| `look(int currentRoom, const string roomNames[])` | Prints a short message describing the current room. |
| `takeItem(const string& itemName, int currentRoom, bool& hasKey, bool& keyTaken)` | Validates and collects the gate key, updating the key state. |
| `unlockGate(const string& target, int currentRoom, bool hasKey, bool& gateUnlocked)` | Checks the target, player location, and key possession before unlocking the gate. |
| `showInventory(bool hasKey)` | Prints whether the player has the gate key. |
| `main()` | Sets up room data and connections, displays room information, reads and dispatches commands, tracks game state, and prints the ending. |

## Data Types and Structures

- **`void`:** Return type for the action functions, which perform an action without returning a value.
- **Enumerations:** `Direction` names the four compass directions and includes `NUM_DIRECTIONS` as an array-size/count value. `Room` names the four rooms and includes `NUM_ROOMS`. `Item` defines `GATE_KEY` and `NUM_ITEMS`.
- **`int`:** Used for enum-indexed room and direction values, including `currentRoom`, loop indexes, and the `connections` destination table. A connection value of `-1` means there is no exit in that direction.
- **`bool`:** Used for game and item state: `gameRunning`, `escaped`, `hasKey`, `gateUnlocked`, `keyTaken`, and the local `hasExits` and `isDirection` flags.
- **`char`:** Used while converting command text to lowercase.
- **`string` (`std::string`):** Stores direction names, room names and descriptions, the input line, parsed commands, and item/target names.
- **`istringstream` (`std::istringstream`):** Parses the command and its optional argument from the same input line, so a missing argument cannot consume the next command.
- **Arrays:** `DIRECTION_NAMES`, `roomNames`, and `roomDescriptions` are string arrays. `connections` is a two-dimensional integer array indexed by room and direction.
- **References and `const`:** Action functions use references for mutable state that must be updated, such as `bool& hasKey`, and `const` references for input strings that are read but not modified.
