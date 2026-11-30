# Instructions

Update this document where indicated [look for the brackets!]. Replace text inside the brackets with your own information. For example: Course Name should be the name of this course, and not the generic words "Course Name".

<br>

## [ Course Name <-- Replace all text in brackets ]

- **[ Dennis Osagiede ]**
- **[ November, 30, 26]**

This paper addresses some of the topic matter covered in research and activity this week. Be sure to include reference links below to the research and information you used to complete this assignment.

## Topic: Terminal

Professional developers use Terminal daily. It's essential to understand some fundamental commands to use the application.

Update the information below to demonstrate your knowledge on this topic.

**1. Using Terminal, there are essential commands to know.**

List the correct Terminal commands to do the actions listed below. Replace **CMD** with the correct command sequence. You can keep or enhance the brief description.

**The last bullet provides an example**.

- `clear` — Clear the screen.
- `pwd` — Show the path to my current folder.
- `ls` — List files and folders.
- `ls -a` — List files and folders, including hidden ones.
- `ls -lah` — List all files and folders with details and easy-to-read file sizes.
- `cd docs` — From my project folder, change into the docs folder.
- `cd /` — Go to the root directory.
- `cd ~` — Go to my home directory.
- `cd ..` — Go up one folder level.
- `cd ../..` — Go up two folder levels.
- `cd ~/OneDrive/Desktop` — Go to my OneDrive Desktop.

**2. Using Terminal...**

**Folder Drop:** Try typing "cd" followed by a space, and then drag a folder into terminal and press return. Test this out and describe your results below.

[ I dragged my `docs` folder into Git Bash, and its path appeared after `cd`. After I pressed Enter, I ran `pwd` and confirmed the path ended in `COS1-Project/docs` ]

## Topic: Version Control & Git

Version control, also known as revision control, records changes to a file or set of files over time so that you can recall specific versions later. In this class, we are learning Git. Update the information below where indicated.

**1. There are three types of version control.**

- **Local version control** keeps the history on one computer so you can return to an earlier version of a file.
- **Centralized version control** keeps the shared history on one server. Developers send their changes to that server.
- **Distributed version control** gives each developer a copy of the project history. Git works this way. You just used it when you committed on your computer and then pushed that commit to GitHub.

**2. Using Terminal, there are also essential Git commands to know.**

List the correct Git commands to do the actions listed below in Terminal. Replace CMD with the correct command and keep or enhance the brief description.

- `git clone https://github.com/ddenstar/COS1-Project.git` — Clone my project repository.
- `git config --global user.name "Dennis Osagiede"` — Set the name Git records on my commits.
- `git config --global user.email "ddenstar@gmail.com"` — Set the email Git records on my commits.
- `git status` — Show my current branch, which files have changed, and which changes are staged for the next commit.
- `git add docs/DOsagiede-VersionControl.md` — From the project folder, stage my Markdown file for the next commit.
- `git commit -m "Document terminal commands and folder drop test"` — Save my staged changes in a commit with a message describing what I changed.
- `git log` — Show the commit history for my current branch, starting with the most recent commit.
- `git --help` — Show Git’s help screen with common commands and a short description of each.

**3. Connecting to GitHub using Terminal.**
HTTPS is the the correct way to connect to GitHub in this course. Describe how you connect to GitHub from Terminal using this protocol. What steps do you take?

To connect through HTTPS, I open my repository on GitHub, click **Code**, select **HTTPS**, and copy the URL. In Git Bash, I go to the folder where I want to keep the project and run `git clone` followed by that URL. Then I run `cd COS1-Project` to enter the repository and `git remote -v` to check that `origin` points to the HTTPS address I copied.

**4. Using .gitignore and Why it's Important**  
Most repositories contain a .gitignore file.

- What is the purpose of this file?
  <br>
    A `.gitignore` file tells Git which untracked files and folders to ignore. In my C++ project, I can use it to keep build files out of my commits.

- What is the "**.DS_Store**" file and why would you want to ignore it?
  <br>
	macOS creates `.DS_Store` to remember how a folder looks in Finder, such as where its icons are placed. I would ignore it because those settings are personal to my computer and don’t affect how my C++ project runs.

- What other file or folder would you want to add to a .gitignore file and why?
  <br>
    I would add `.vs/` to my `.gitignore` because Visual Studio uses that folder for local settings and cached files. Visual Studio can recreate it when someone opens my project.

<br>

# Reference Links

Replace the example references below with your own links and recommended resources. It is acceptable to provide multiple links for a single topic and to use material provided to you in this class. You are encouraged to link to your own independent research as well.

[The diagrams in _Pro Git_ helped me understand where Git keeps my project history. When I committed my assignment in Visual Studio, the commit was on my computer. Pushing it sent that commit to GitHub.

**Terminal Commands**  
[GNU Coreutils Manual — Listing files with ls](https://www.gnu.org/software/coreutils/manual/html_node/ls-invocation.html)

**Three Types of Version Control**  
[Pro Git — About Version Control](https://git-scm.com/book/en/v2/Getting-Started-About-Version-Control)

**Git Commands**  
[Git Command Reference](https://git-scm.com/docs)

**Connecting to GitHub using Terminal**  
[GitHub Docs — Cloning a repository](https://docs.github.com/en/repositories/creating-and-managing-repositories/cloning-a-repository)

**Using .gitignore and Why it's Important**  
[Git Documentation — Ignoring files with .gitignore](https://git-scm.com/docs/gitignore)
