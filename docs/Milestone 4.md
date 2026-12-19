1. Final features added
By the end of the project, Textcraft had grown from a basic text adventure into a survival game with several connected systems. Players can gather resources, craft items, manage and equip inventory, and fight different mobs in turn-based combat. I also added difficulty levels and the ability to save and load worlds, so players can continue a world later. These features made the game feel much more complete than the original version.

2. Refactoring improvements
I organized the code into separate classes for areas like the introduction, gameplay, combat, and resources. That made it easier to work on one part without having all the game logic in one place. I also improved the game flow and menu handling as the features grew. This taught me that making code easier to maintain is an important part of development, not just adding features.

3. Bug fixes
During testing, I fixed a healing issue so eating raw beef or steak from the inventory actually restores the player’s health. I also improved combat number formatting so displayed health and damage values show no more than two decimal places. For Hard mode, the game now gives a defeat message and removes the defeated world save, matching the higher stakes of that difficulty.

4. Usability updates
I made the menus clearer and improved how the game responds to player choices. Players receive feedback when they enter an invalid or empty choice, and after defeating mobs they can choose whether to continue searching or return to the actions list. The inventory also explains available actions like equipping, eating, or dropping items. These updates helped make the game easier to understand and play.