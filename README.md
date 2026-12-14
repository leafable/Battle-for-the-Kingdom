# Project Overview: 
    What does the application do?
The application initializes a two-player game, with each player having three characters. The characters move through the map and can perform different actions. These actions include attack, defense, special attack, use potion, and trade potion. These are all used to eliminate the opposing player's characters until one player has no characters left.
# Team Members: 
    Each team member and their primary responsibilities.
- Aleksandr: Map, Obstacles, Exceptions, Warrior
- Brandon: PlayerManager, Inventory, Tech docs
- Charlie: Character, Archer, Mage

# Features: 
    The game creates the map, players, characters, and the initial inventory. The players select a character and can then choose from the following actions:
- Move a character, or skip movement
- Attack
- Special Attack
- Defend
- Use Item
- Transfer Item

# Class Design: 
    Major classes and responsibilities.
- Obstacle: Creates obstacles and holds the position and size of the obstacle on the map. There are getter functions to access the data.
- Map: Creates an 8x8 grid that the players can view and use to move their characters.
- Character: A parent class that provides the basis for the Archer, Mage, and Warrior characters.
- Archer: Derived class that handles character-specific functionality for an archer such as ranged attacks and a powershot special ability.
- Mage: Derived class that creates a mage character and handles specific attributes like healing powers.
- Warrior: Derived class that has warrior-specific functions and abilities.
- System: This handles the overall program and where the objects are created, like the map, characters, player manager, and more.
- Point: A class that is used to simplify how we store, access, and manipulate coordinates on the map.
- PlayerManager: This handles the functionality for letting each player take their turn, choosing from the different options like move, attack, defend, etc. It keeps track of the characters and switches turns until someone loses, meaning all their characters are eliminated.
- Inventory: Creates a way for characters to hold items. They can use, store, and transfer items.

# Building: 
A CMakeLists.txt has been included, containing all the source and header files necessary to build a working .exe to run the program. No additional files are needed outside of the code files themselves.

# Running: 
Once the .exe is created, click on the .exe file to begin the program.

# Data Storage: 
No data is stored or loaded when running this program. Once the program is closed, the data will be erased, and running it again resets everything.

# Known Limitations: 
    Important limitations or unfinished functionality.
- There is only one item type available for inventory.
- The program does not save or load data, so matches cannot be paused.
- While the obstacles are randomly generated using a seed, a way to replay a match using a set seed has not yet been implemented.
- All characters are spawned in the same place each time. A future implementation could add support for randomly generated character positions.
