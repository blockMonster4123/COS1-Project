# Project & Portfolio 1

### Michael Chouljian

Hello my name is Michael. I am a student from Orlando. The purpose of this repository is to practice development using version control. This work will help me begin to build a portfolio of skills and accomplishment that can be shared in the future.
<br>
## 📢 &nbsp; Weekly Stand Up

Each week I will summarize my milestone activity and progress by writing a stand-up. A stand-up is meant to be a succinct update on how things are going. Use these prompts as a guide on what to write about:

⚙️ Overview - What I worked on this past week
<br>
🌵 Challenges - What problems did I have & how I'm addressing them
<br>
🏆 Accomplishments - What is something I "leveled up" on this week
<br>
🔮 Next Steps - What I plan to prioritize and do next

<br>

### Week 1

Throughout the week, I've been working on creating the classes for the foundation of my project and started to make the main console of where the game will be played. Some obstacles I've encountered is figuring out how to do an attack cooldown for one of the enemies the user will face. I still haven't found a way to address the obstacle yet but I'm currently looking over past material I made in the months learning the language to see if there's a solution there and will take the time to research it. I've learned a new way to randomize the damage a enemy will do to the user when they attack them. I planned to continue improving the main file I will be using for the game, create a support items class for the user to use like a healing potion, and lastly to create the class to store the text colors while making an attempt at ASCII art.

### Week 2

I have worked on making the text code for the fighting sequences as well as implementing damage control for the player and mobs. So far, a obstacle I've encountered would be figuring out how the player can craft and upgrade their gear to fight better. I planned to make another class for resources the player can collect such as wood, leather, etc. I improved the user useability by using switch statements as well as using structs and vectors for my armor class. Planned to continue the fight text and see if I can randomize the armor pieces the mobs can wear.

### Week 3

I have worked on updating my introduction better and improved its user input. I've also added the start of the actions list the player can choose ranging from gathering resources, item crafting for better armor and weapons, and finding mobs to fight. Some improvements would be making the user input better for the introduction and even the game menu with the action list. A new feature I added is having three out of the four mobs be able to already have armor and it depends based on a percent chance and can determine the material the armor is made out of. I mentioned four due to adding a 'mini boss' mob of the same type but with an increase in health. An obstacle I've encountered is figuring out how to randomize two of the mobs health pool and damage output. I had found out how to do this a few days ago while searching up different ways to randomize number. The next primary goals of mine for week 4 is to complete my fight text, connect everything to the game menu action list, and to clean up the code while finding bugs or issues to resolve.

### Week 4

This week, I finished improving the project’s structure and gameplay experience. I organized combat through the FightText class, reviewed the classes for invalid input patterns and unnecessary code, and planned a complete world-saving system that supports names, difficulty levels, health, inventory items, and equipped items. I finished the core Textcraft console game, including difficulty selection, resource gathering, crafting, inventory management, mob combat, armor, weapons, healing, fleeing, and respawning. I polished menu validation, separated mob combat into FightText, and prepared persistent world saves that allow players to create, load, and continue worlds. The main challenges were organizing a growing codebase, managing combat and inventory state across classes, and validating console input safely. I overcame these by separating responsibilities into dedicated classes, using helper functions and switch statements, and checking every input before converting or using it. I also had to account for save-state consistency, especially when restoring inventory counts and equipped items. The most valuable takeaway was learning how to design maintainable C++ programs. I learned that clear class responsibilities, consistent naming, reusable helpers, and careful state management make a large project easier to extend and debug. Next, I would complete and test the world-save feature, along with possibly adding a world map, additional mobs and crafting recipes, more player statistics, and better combat balancing.