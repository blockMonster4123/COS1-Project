# Instructions

Update this document where indicated [look for the brackets!]. Replace text inside the brackets with your own information. For example: Course Name should be the name of this course, and not the generic words "Course Name".
<br>
## COS155-L

- **Michael Chouljian**
- **11/25/2026**

This paper addresses some of the topic matter covered in research and activity this week. Be sure to include reference links below to the research and information you used to complete this assignment.

## Topic: Terminal

Professional developers use Terminal daily. It's essential to understand some fundamental commands to use the application.

Update the information below to demonstrate your knowledge on this topic.

**1. Using Terminal, there are essential commands to know.**

List the correct Terminal commands to do the actions listed below. Replace **CMD** with the correct command sequence. You can keep or enhance the brief description.

**The last bullet provides an example**.

- cls : Clear the Screen
- cd : Print the "Working Directory"
- dir : List files and folders
- dir /a : List files and folders, including invisible files
- dir /a:h : List all files and folders, in human readable form
- cd < folder> : Change directory
- cd \\ : Change directory, go to root directory
- cd /d %USERPROFILE% : Change directory and go to user home directory
- cd .. : Change directory, go up one folder level
- cd ..\\ .. : Change directory, go up two folder levels
- cd /d %USERPROFILE%\Desktop : Change directory to my desktop!

**2. Using Terminal...**

**Folder Drop:** Try typing "cd" followed by a space, and then drag a folder into terminal and press return. Test this out and describe your results below.

When I typed `cd` followed by a space and dragged a folder from File Explorer into the Terminal, its full directory path was automatically entered into the command line. After pressing Enter, the working directory changed to the folder I had dragged into Terminal.

## Topic: Version Control & Git

Version control, also known as revision control, records changes to a file or set of files over time so that you can recall specific versions later. In this class, we are learning Git. Update the information below where indicated.

**1. There are three types of version control.**

- Local Version Control System (LVCS)
- Centralized Version Control System (CVCS)
- Distributed Version Control System (DVCS)

**2. Using Terminal, there are also essential Git commands to know.**

List the correct Git commands to do the actions listed below in Terminal. Replace CMD with the correct command and keep or enhance the brief description.

- git clone < repository URL> : Clone a repository
- git config --global user.name "Your Name" : Set-up a global user name
- git config --global user.email "your-email@example.com" : Set-up a global email address (to match my GitHub account email)
- git status : Shows the current state of your directory and staging area
- git add : Add modified files to the next commit
- git commit -m "Commit message" : Make a commit with a new message
- git log : Show my commit history
- git help : Show Git's help screen

**3. Connecting to GitHub using Terminal.**
HTTPS is the the correct way to connect to GitHub in this course. Describe how you connect to GitHub from Terminal using this protocol. What steps do you take?

The steps I need to take are:
1. Sign in to my GitHub account and navigate to the repository I want to work with.
2. Click the Code button on the repository page.
3. Select the HTTPS option and copy the repository URL.
4. Open Terminal and use the cd command to navigate to the directory where I want to save the repository.
5. Enter "git clone" followed by the HTTPS repository URL.
6. Press Enter.
7. If authentication is required, I sign in using GitHub's supported authentication method.

**4. Using .gitignore and Why it's Important**  
Most repositories contain a .gitignore file.

- What is the purpose of this file?
**A .gitignore file tells Git which files and folders it should ignore when tracking changes and preparing commits.**

- What is the "**.DS_Store**" file and why would you want to ignore it?
**A .DS_Store file is a hidden file automatically created by macOS Finder. It stores folder-specific information, such as icon positions, window settings, and display preferences. I would want to ignore this file because it contains unnecessary, computer-specific information that is not important to the actual project.**

- What other file or folder would you want to add to a .gitignore file and why?
**I would add the .vs/ folder, along with the Debug/ and Release/ folders, to my .gitignore file when working with Visual Studio projects. These folders contain generated build files, temporary data, and IDE-specific settings that do not need to be shared with other developers. Ignoring them keeps the repository cleaner and prevents unnecessary files from being committed.**

# Reference Links

Replace the example references below with your own links and recommended resources. It is acceptable to provide multiple links for a single topic and to use material provided to you in this class. You are encouraged to link to your own independent research as well.

**The resources I found most helpful were the official Git documentation and GitHub documentation. They helped me understand the differences between the three types of version control, learn essential Git commands, and understand how to connect a local repository to GitHub using HTTPS. I also found Microsoft's documentation useful for checking the correct Windows Terminal commands.**

**Terminal Commands**
[cd Command](https://learn.microsoft.com/en-us/windows-server/administration/windows-commands/cd)
[dir Command](https://learn.microsoft.com/en-us/windows-server/administration/windows-commands/dir)

**Three Types of Version Control**
[About version control](https://git-scm.com/book/en/v2/Getting-Started-About-Version-Control)

**Git Commands**
[Official git reference](https://git-scm.com/docs)

**Connecting to GitHub using Terminal**
[Cloning a repository](https://docs.github.com/en/repositories/creating-and-managing-repositories/cloning-a-repository)
[About remote repositories and HTTPS](https://docs.github.com/en/get-started/git-basics/about-remote-repositories)

**Using .gitignore and Why it's Important**
[Ignoring files](https://docs.github.com/en/get-started/git-basics/ignoring-files)