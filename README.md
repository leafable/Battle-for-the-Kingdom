# Project Overview: 
    What does the application do?
The application initializes game, where there is a map where there are two players and each player has three characters. The characters move through the map and can perform different actions. These actions include attack, defense, special attack, use potion, and trade potion. These are all used to eliminate the opposing players characters, until one player has no characters left.
# Team Members: 
    Each team member and their primary responsibilities.
- Aleksandr: Map, Obstacles, Exceptions, Warrior
- Brandon: PlayerManager, Inventory, Tech docs
- Charlie: Character, Archer, Mage

# Features: 
    The game creates the map, players, characters and the initial inventory. The players select a character and they can choose from the following actions:
- Move a character, or skip movement
- Attack
- Special Attack
- Defend
- Use Item
- Transfer Item

# Class Design: 
    Major classes and responsibilities.
- Obstacle: Creates obstacles and holds the position and size of the obstacle on the map. There are getter functions to access the data.
- Map: Creates and 8x8 grid that the players can view and use to move their characters
- Character: A parent class that provides the basis for the Archer, Mage, and Warrior characters
- Archer: Derived class that handles character specific functionality for an archer such as ranged attacks and a powershot special ability
- Mage: Derived class that creates a mage character and handles specific attributes like healing powers
- Warrior: Derived class that has warrior specific functions and abilities
- System: This handles the overall program and where the objects are created like the map, characters, playerManager and more.
- Point: A class that is used to simplify how we store, access, and manipulate coordinates on the map
- PlayerManager: This handles the functionality for letting each player take their turn, choosing from the different options like move, attack, defend, etc. It keeps track of the characters and switches turns until someone loses, meaning all their characters have died.
- Inventory: Creates a way for characters to hold items. They can use items, store them, and transfer them.

# Building: 
There is a CMakeList that includes all the source and header files to create and exe for the program. There are no additional files that are needed outside of the code files themselves.

# Running: 
Once the exe is created, click on the .exe file to begin the program.

# Data Storage: 
Data is not stored for this program. Once the program closes the data is erased and opening it again with reset everything.

# Known Limitations: 
    Important limitations or unfinished functionality.
- There is only one item type available for inventory.
- 
