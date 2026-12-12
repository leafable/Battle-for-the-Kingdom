//
// Created by leafy on 11/19/2026.
//

#include "System.h"
#include <iostream>

int System::randomSeed = static_cast<int>(random_device{}());

System::System() : seed(randomSeed), obstacles(defaultNumObstacles, seed), map(obstacles.getObstacles()) {
}

void System::printMap() {
    for (const auto& str : map.getMapStr(players.getPlayers())) {
        cout << str << endl;
    }
}

void System::runProcess() {
    do {
        printMap();
        cout << endl << "Turn " << players.getTurns() << " | Player " << players.getCurrentPlayerID() << endl;
        players.nextTurn(map);
    } while (!players.isWin());

    if (players.getCurrentPlayerID() == 1) {
        std::cout << "Player 1 wins!" << std::endl;
    } else {
        std::cout << "Player 2 wins!" << std::endl;
    }
}

// void System::runProcess() {
//
//     int selection_main{};
//     int turns = 1;
//
//     do {
//         bool currentPlayer{};
//
//         do {
//             printMap();
//
//             cout << endl;
//             cout << "Turn " << turns << " | Player " << currentPlayer + 1 << endl;
//             cout << "Select a character:" << endl;
//             cout << "1. Warrior (HP: " << players.getPlayers()[currentPlayer].getCharacters()[0]->getCurrentHealth() << "/" << players.getPlayers()[currentPlayer].getCharacters()[0]->getMaxHealth() << ")" << endl;
//             cout << "2. Archer (HP: " << players.getPlayers()[currentPlayer].getCharacters()[1]->getCurrentHealth() << "/" << players.getPlayers()[currentPlayer].getCharacters()[1]->getMaxHealth() << ")" << endl;
//             cout << "3. Mage (HP: " << players.getPlayers()[currentPlayer].getCharacters()[2]->getCurrentHealth() << "/" << players.getPlayers()[currentPlayer].getCharacters()[2]->getMaxHealth() << ")" << endl;
//             cout << "4. Skip turn" << endl;
//             cout << "0. Quit" << endl;
//
//             selection_main = getSelection(0, 4);
//
//             if (selection_main == 1) {
//                 // Warrior
//
//             }
//             if (selection_main == 2) {
//                 // Archer
//
//             }
//             if (selection_main == 3) {
//                 // Mage
//
//             }
//             if (selection_main == 4) {
//                 currentPlayer = !currentPlayer;
//                 continue;
//             }
//             if (selection_main == 0) {
//                 cout << "Exiting..." << endl;
//                 exit(0);
//             }
//
//             PlayerManager::displayMainMenu();
//
//             int selection_action{};
//             selection_action = getSelection(0, 7);
//
//             if (selection_action == 1) {
//                 // Move
//
//             }
//             else if (selection_action == 2) {
//                 // Attack
//
//             }
//             else if (selection_action == 3) {
//                 // Special ability
//
//             }
//             else if (selection_action == 4) {
//                 // Use potion
//
//             }
//             else if (selection_action == 5) {
//                 // Transfer item
//
//             }
//             else if (selection_action == 6) {
//                 // Defend
//
//             }
//             else if (selection_action == 7) {
//                 // Pass
//
//             }
//
//             currentPlayer = !currentPlayer;
//
//         } while (currentPlayer);
//
//         turns++;
//
//     } while (selection_main != 0);
// }

int System::getSelection(const int min, const int max, const string &text, const string &error) {
    bool flag{};
    int input;

    do {
        if (!cin || flag) {
            flag = false;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << error << endl;
        }

        cout << text;
        cin >> input;

        if (input < min || input > max) {
            flag = true;
        }
    } while (!cin || flag);

    return input;
}

int System::getSelection(const int min, const int max) {
    return getSelection(min, max, "Selection: ", "Error: Invalid selection!");
}