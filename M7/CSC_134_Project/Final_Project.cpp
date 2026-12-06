/*
CSC - 134
M6HW1 - Choose Your Own Adventure (Gold)
[Gibsonj] - [GPT-6 Luna]
11/30/26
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
    NUM_ROOMS
};

enum Item {
    GATE_KEY,
    NUM_ITEMS
};

void showHelp() {
    cout << "Commands: north/n, east/e, south/s, west/w" << endl;
    cout << "          take key, unlock gate, look, inventory, quit/q" << endl;
}

void look(int currentRoom, const string roomNames[]) {
    cout << "You search the " << roomNames[currentRoom] << " carefully." << endl;
}

void takeItem(const string& itemName, int currentRoom, bool& hasKey, bool& keyTaken) {
    if (itemName.empty()) {
        cout << "Take what?" << endl;
    } else if (itemName == "key" && currentRoom == GREENHOUSE && !keyTaken) {
        hasKey = true;
        keyTaken = true;
        cout << "You pick up the gate key." << endl;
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

void showInventory(bool hasKey) {
    if (hasKey) {
        cout << "Inventory: gate key" << endl;
    } else {
        cout << "Inventory: empty" << endl;
    }
}

int main() {
    const string DIRECTION_NAMES[NUM_DIRECTIONS] = {
        "north", "east", "south", "west"
    };

    string roomNames[NUM_ROOMS] = {
        "Entrance Hall",
        "Greenhouse",
        "Library",
        "Courtyard"
    };

    string roomDescriptions[NUM_ROOMS] = {
        "A quiet hall with portraits watching every move.",
        "Warm sunlight shines on rows of plants and dusty pots.",
        "Tall shelves hold old books beneath a brass reading lamp.",
        "The locked gate to freedom stands before you."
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
    connections[GREENHOUSE][NORTH] = ENTRANCE;
    connections[LIBRARY][SOUTH] = ENTRANCE;
    connections[COURTYARD][WEST] = ENTRANCE;

    bool gameRunning = true;
    bool escaped = false;
    bool hasKey = false;
    bool gateUnlocked = false;
    bool keyTaken = false;
    int currentRoom = ENTRANCE;

    cout << "THE GREENHOUSE ESCAPE" << endl;
    cout << "A sign reads: Find the gate key, unlock the courtyard gate, and escape." << endl;
    cout << "Type 'help' at any time for commands." << endl;

    while (gameRunning) {
        cout << "\nYou are in the " << roomNames[currentRoom] << "." << endl;
        cout << roomDescriptions[currentRoom] << endl;

        if (currentRoom == GREENHOUSE && !keyTaken) {
            cout << "A brass gate key glints beneath a red flowerpot." << endl;
        }
        if (currentRoom == LIBRARY) {
            cout << "A note says: 'The gate key was hidden where the plants grow.'" << endl;
        }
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
        } else if (command == "look" || command == "l") {
            look(currentRoom, roomNames);
        } else if (command == "take") {
            string itemName;
            commandInput >> itemName;
            for (char &character : itemName) {
                character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
            }
            takeItem(itemName, currentRoom, hasKey, keyTaken);
        } else if (command == "unlock") {
            string target;
            commandInput >> target;
            for (char &character : target) {
                character = static_cast<char>(tolower(static_cast<unsigned char>(character)));
            }
            unlockGate(target, currentRoom, hasKey, gateUnlocked);
        } else if (command == "inventory" || command == "i") {
            showInventory(hasKey);
        } else if (command == "quit" || command == "q") {
            gameRunning = false;
        } else {
            cout << "I do not understand that command. Type 'help'." << endl;
        }

    }

    if (escaped) {
        cout << "\nThe gate swings open. You step into the sunlight - you escaped!" << endl;
    } else {
        cout << "\nYou leave the greenhouse adventure unfinished." << endl;
    }

    cout << "Thanks for playing!" << endl;
    return 0;
}