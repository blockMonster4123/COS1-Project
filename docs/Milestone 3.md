1. Features added
	* A resource class to store all the resources the player can collect to make new armor and weapons.
	* Start of a crafting system.
	* Added inventory support for storing resources and crafted weapons, with a maximum stack size.
	- Added crafting recipes that consume the required materials and add the crafted item to the player’s inventory.
	- Added damage values for zombies, skeletons, and spiders across difficulty levels and armor types.
	- Added randomized skeleton damage and mob armor encounters.
	- Added armor encounter chances for zombies, zombie leaders, and skeletons, including difficulty-based chances for the number of armor pieces equipped.
	- Added an action menu where players can choose what to do in the world.
2. Updates to system design
	* Separated player, resource, inventory, weapon, armor, and hostile-mob responsibilities into distinct classes.
	- Added enums to represent resource types, inventory items, mobs, armor sets, and difficulty levels.
	- Added methods to handle resource gathering, crafting, damage selection, and mob armor generation.
3. Refactoring improvements
	* Reused shared logic for validating input and generating random values.
	- Organized related statistics and behaviors into their corresponding classes.
	- Used data-driven collections for action choices and mob damage values, making them easier to update.
4. Input validation improvements
	* Added checks for empty input and choices that don’t match the available options.
	- Restricted menu choices to the listed number or its corresponding number word.
	- Restricted confirmation responses to yes, y, no, n, ignoring letter case and surrounding whitespace.
	- Re-prompted with the relevant question after invalid input, and rejected answers with unrelated extra text.
5. What I changed and why
	* I changed the way the mobs will be able to fight the player to be able generate armor when they encountered the player based on percentages from the difficulty chosen so the fight shouldn't be too easy. It should help the player decide if they are too under geared and can determine to flee from the fight.