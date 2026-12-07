/*
CSC - 134
M7FINAL_PROJECT - The Greenhouse Escape
[Gibsonj] - [GPT-6 Luna]
12/6/26
*/

#include <iostream>
#include <string>
#include <cctype>
#include <sstream>
using namespace std;

enum Direction {
    NORTH,
    EAST,
    SOUTH,
    WEST,
    NUM_DIRECTIONS
};

enum Room {
    ENTRANCE,
    GREENHOUSE,
    LIBRARY,
    COURTYARD,
    LEVER_ROOM,
    NUM_ROOMS
};

enum Item {
    GATE_KEY,
    NUM_ITEMS
};

void showHelp() {
    cout << "Commands: north/n, east/e, south/s, west/w" << endl;
    cout << "          search shelf/shelves or pot/pots, take key/note" << endl;
    cout << "          read/use note, unlock gate, pull lever, inventory, quit/q" << endl;
}

void takeItem(const string& itemName, int currentRoom, bool keyFound, bool noteFound,
              bool& hasKey, bool& keyTaken, bool& hasNote) {
    if (itemName.empty()) {
        cout << "Take what?" << endl;
    } else if (itemName == "key" && currentRoom == GREENHOUSE && !keyFound) {
        cout << "Search the greenhouse first." << endl;
    } else if (itemName == "key" && currentRoom == GREENHOUSE && !keyTaken) {
        hasKey = true;
        keyTaken = true;
        cout << "You pick up the gate key." << endl;
    } else if (itemName == "note" && hasNote) {
        cout << "You already have the note." << endl;
    } else if (itemName == "note" && !noteFound) {
        cout << "Search the library shelves first." << endl;
    } else if (itemName == "note" && currentRoom != LIBRARY) {
        cout << "The note is in the Library." << endl;
    } else if (itemName == "note") {
        hasNote = true;
        cout << "You add the note to your inventory." << endl;
    } else if (keyTaken || hasKey) {
        cout << "You already have the gate key." << endl;
    } else {
        cout << "There is no key here." << endl;
    }
}

void unlockGate(const string& target, int currentRoom, bool hasKey, bool& gateUnlocked) {
    if (target != "gate") {
        cout << "Unlock what?" << endl;
    } else if (currentRoom != ENTRANCE) {
        cout << "The gate is too far away from here." << endl;
    } else if (!hasKey) {
        cout << "You need the gate key first." << endl;
    } else {
        gateUnlocked = true;
        cout << "The key turns. The courtyard gate is unlocked!" << endl;
    }
}

void showInventory(bool hasKey, bool hasNote) {
    cout << "Inventory:";
    if (hasKey) {
        cout << " gate key";
    }
    if (hasNote) {
        cout << (hasKey ? ", note" : " note");
    }
    if (!hasKey && !hasNote) {
        cout << " empty";
    }
    cout << endl;
}

int main() {
    const string DIRECTION_NAMES[NUM_DIRECTIONS] = {
        "north", "east", "south", "west"
    };

    string roomNames[NUM_ROOMS] = {
        "Entrance Hall",
        "Greenhouse",
        "Library",
        "Courtyard",
        "Dungeon"
    };

    string roomDescriptions[NUM_ROOMS] = {
        "A quiet hall with portraits watching every move.",
        "Warm sunlight shines on rows of plants and dusty pots.",
        "Tall shelves hold old books beneath a brass reading lamp.",
        "The locked gate to freedom stands before you.",
        "Cold, damp stone closes in around you. Rusted rings are fixed to the walls, and an old wooden lever protrudes beside a dark crack in the floor."
    };

    int connections[NUM_ROOMS][NUM_DIRECTIONS];
    for (int room = 0; room < NUM_ROOMS; room++) {
        for (int direction = 0; direction < NUM_DIRECTIONS; direction++) {
            connections[room][direction] = -1;
        }
    }

    connections[ENTRANCE][NORTH] = LIBRARY;
    connections[ENTRANCE][EAST] = COURTYARD;
    connections[ENTRANCE][SOUTH] = GREENHOUSE;
    connections[ENTRANCE][WEST] = LEVER_ROOM;
    connections[GREENHOUSE][NORTH] = ENTRANCE;
    connections[LIBRARY][SOUTH] = ENTRANCE;
    connections[COURTYARD][WEST] = ENTRANCE;
    connections[LEVER_ROOM][EAST] = ENTRANCE;

    bool gameRunning = true;
    bool escaped = false;
    bool hasKey = false;
    bool gateUnlocked = false;
    bool keyTaken = false;
    bool keyFound = false;
    bool noteFound = false;
    bool hasNote = false;
    bool trapped = false;
    int currentRoom = ENTRANCE;

    cout << "THE GREENHOUSE ESCAPE" << endl;
    cout << "A sign reads: Find the gate key, unlock the courtyard gate, and escape." << endl;
    cout << "Type 'help' at any time for commands." << endl;

    while (gameRunning) {
        cout << "\nYou are in the " << roomNames[currentRoom] << "." << endl;
        cout << roomDescriptions[currentRoom] << endl;

        if (currentRoom == ENTRANCE) {
            cout << "A sign reads: 'East courtyard gate - key required.'" << endl;
        }

        cout << "Exits: ";
        bool hasExits = false;
        for (int direction = 0; direction < NUM_DIRECTIONS; direction++) {
            if (connections[currentRoom][direction] != -1) {
                cout << DIRECTION_NAMES[direction] << " ";
                hasExits = true;
            }
        }
        if (!hasExits) {
            cout << "none";
        }
        cout << endl;

        string inputLine;
        cout << "\nWhat would you like to do? ";
        if (!getline(cin, inputLine)) {
            break;
        }

        istringstream commandInput(inputLine);
        string command;
        if (!(commandInput >> command)) {
            continue;
        }

        for (char &character : command) {
            character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
        }

        bool isDirection = false;
        for (int direction = 0; direction < NUM_DIRECTIONS; direction++) {
            if (command == DIRECTION_NAMES[direction] ||
                (command == "n" && direction == NORTH) ||
                (command == "e" && direction == EAST) ||
                (command == "s" && direction == SOUTH) ||
                (command == "w" && direction == WEST)) {
                isDirection = true;

                int destination = connections[currentRoom][direction];
                if (destination == -1) {
                    cout << "You cannot go that way." << endl;
                } else if (destination == COURTYARD && !gateUnlocked) {
                    cout << "The courtyard gate is locked. Find the key and unlock it." << endl;
                } else {
                    currentRoom = destination;
                }
                break;
            }
        }

        if (currentRoom == COURTYARD && gateUnlocked) {
            escaped = true;
            gameRunning = false;
        }

        if (isDirection) {
            continue;
        }

        if (command == "help" || command == "h") {
            showHelp();
        } else if (command == "search") {
            string target;
            commandInput >> target;
            for (char &character : target) {
                character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
            }

            if (target.empty()) {
                if (currentRoom == LIBRARY) {
                    cout << "Search where? Try 'search shelf' or 'search shelves'." << endl;
                } else if (currentRoom == GREENHOUSE) {
                    cout << "Search where? Try 'search pot' or 'search pots'." << endl;
                } else {
                    cout << "There is nothing here that needs searching." << endl;
                }
            } else if (currentRoom == GREENHOUSE && target != "pot" && target != "pots") {
                cout << "You find nothing useful there. Try 'search pot' or 'search pots'." << endl;
            } else if (currentRoom == GREENHOUSE && !keyFound) {
                keyFound = true;
                cout << "You search beneath a red flowerpot and find a brass gate key. Use 'take key' to pick it up." << endl;
            } else if (currentRoom == GREENHOUSE && keyTaken) {
                cout << "You already took the gate key from beneath the red flowerpot." << endl;
            } else if (currentRoom == GREENHOUSE) {
                cout << "The gate key is still beneath the red flowerpot. Use 'take key' to pick it up." << endl;
            } else if (currentRoom == LIBRARY && target != "shelf" && target != "shelves") {
                cout << "You find nothing useful there. Try 'search shelf' or 'search shelves'." << endl;
            } else if (currentRoom != LIBRARY) {
                cout << "There is nothing here that needs searching." << endl;
            } else if (!noteFound) {
                noteFound = true;
                cout << "You search the shelves and find a folded note. Take it to add it to your inventory." << endl;
            } else if (hasNote) {
                cout << "You already took the note from the shelves." << endl;
            } else {
                cout << "The note is still on the shelf. Use 'take note' to pick it up." << endl;
            }
        } else if (command == "take") {
            string itemName;
            commandInput >> itemName;
            for (char &character : itemName) {
                character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
            }
            takeItem(itemName, currentRoom, keyFound, noteFound, hasKey, keyTaken, hasNote);
        } else if (command == "unlock") {
            string target;
            commandInput >> target;
            for (char &character : target) {
                character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
            }
            unlockGate(target, currentRoom, hasKey, gateUnlocked);
        } else if (command == "pull") {
            string target;
            commandInput >> target;
            for (char &character : target) {
                character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
            }
            if (target != "lever") {
                cout << "Pull what?" << endl;
            } else if (currentRoom != LEVER_ROOM) {
                cout << "There is no lever here." << endl;
            } else {
                trapped = true;
                gameRunning = false;
                cout << "The old lever groans. The floor opens beneath you, dropping you into a deep pit." << endl;
            }
        } else if (command == "read" || command == "use") {
            string itemName;
            commandInput >> itemName;
            for (char &character : itemName) {
                character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
            }
            if (itemName != "note") {
                cout << "You cannot read that." << endl;
            } else if (!hasNote) {
                cout << "You do not have a note to read." << endl;
            } else {
                cout << "The note reads: 'The gate key was hidden where the plants grow.'" << endl;
            }
        } else if (command == "inventory" || command == "i") {
            showInventory(hasKey, hasNote);
        } else if (command == "quit" || command == "q") {
            gameRunning = false;
        } else {
            cout << "I do not understand that command. Type 'help'." << endl;
        }

    }

    if (escaped) {
        cout << "\nThe gate swings open. You step into the sunlight - you escaped!" << endl;
    } else if (trapped) {
        cout << "\nThere is no way out. You are trapped in the pit forever." << endl;
    } else {
        cout << "\nYou leave the greenhouse adventure unfinished." << endl;
    }

    cout << "Thanks for playing!" << endl;
    return 0;
}