# Technical Documentation 

**Architecture**: The system class handles creating the objects that are necessary to run the program like the map, obstacles, and player manager. The player manager creates the players and handles main game functionality like displaying menus and taking user input to perform different character functions.
Object relationships: 
- PlayerManager is dependent on the Player class to create the two players
- Player is dependent on characters and it's derived classes Archer, Mage, and Warrior
- Each of the characters is dependent on inventory, since each character has an inventory
- Character is the parent class and archer, mage, and warrior are child classes


**Design Decisions**: We decided that we wanted to keep most of the functionality for the game in PlayerManager as opposed to previous programs that have had most of the functionality in System. This was easier to keep track of the same player and the character they choose throughout the whole turn. We wanted to have a Character parent class since each child class share a large part of their basic functionality.

**Persistence Strategy**: We currently are not saving any data from the game to continue a game if the program is closed and reopened. If we wanted to we could store the information in a map.txt file and players.txt. Then the user would be able to open the program and resume playing from where they left off.

**Development approach**: We divided the work between the map, characters, and players since there were three team members. Each team member would collaborate with the others by working on an implementation that made is easiest to connect the parts. This was things like deciding what the best type of data structure was to store and manage data, or deciding what type of getter and setter functions we needed to gain access to private data memebers in that class.

**Composition**: System is at the top level of managing the program. PlayerManager and Map gets created and opened through System. Map creates obstacles that are placed on the map. PlayerManager handles the game functionality and create the players. Each player has Characters, each Character has an Inventory, and Inventory stores objects of type Item.

**Technical challenges**: One issue that we had was deciding the order of how we wanted to present the menu options to the player. First we had all the options displayed together, but we decided it made more sense to present a move menu and an action menu separately. We had the character be chosen after the move menu in the first draft, but later implemented it to go first, so the player would choose the character, then that character would be used for the rest of the turn. 

**Future Projects**: For future projects, we wanted to option to add more characters types or different items for the inventory like an attack potion or a freeze potion. We have a base class for character that can be used for more character types. Item is a struct that could be copied or made into a base class for more potions. Map and obstacles are easily scalable to create more space if there are more characters on the map.