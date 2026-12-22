## 🎮 About the Project

**PawVenture** is a 2D endless runner game developed using C++ and SFML 3.1.

The project demonstrates object-oriented programming, game development concepts, event handling, collision detection, animation, and graphical user interface design.

Players control a cat character and navigate through obstacles while trying to achieve the highest possible score.

The game also includes multiple screens, difficulty settings, sound effects, background music, and a leaderboard system.

## ✨ Features

- **Interactive Main Menu** – Navigate between different game screens.
- **Multiple Difficulty Levels** – Choose Easy, Medium, or Hard.
- **Character Movement** – Make the cat jump and slide to avoid obstacles.
- **Obstacle System** – Obstacles spawn and move across the screen.
- **Collision Detection** – Detect interactions between the player and obstacles.
- **Live Game HUD** – View gameplay information during the game.
- **Pause and Resume** – Pause or continue the game whenever needed.
- **Audio Management** – Background music, sound effects, mute controls, and volume adjustment.
- **Leaderboard** – Track high scores across difficulty levels.
- **High Score System** – Save new records with a player name.
- **Animated Main Menu** – Includes animated visual elements and effects.
- **Interactive UI** – Buttons with hover effects and click interactions.

## 🛠️ Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Core programming language |
| SFML 3.1 | Graphics, audio, window management, and input handling |
| Visual Studio | Development environment |
| Git & GitHub | Version control and collaboration |

## 🧠 C++ Concepts Used

This project demonstrates several programming concepts:

- Object-Oriented Programming (OOP)
- Classes and Objects
- Encapsulation
- Inheritance
- Polymorphism and Virtual Functions
- Constructors and Destructors
- Enumerations (`enum class`)
- Pointers and `std::optional`
- Vectors and STL components
- Event Handling
- Collision Detection
- Game Loops and Delta Time
- Lambda Functions
- Conditional Statements and Functions
- File Handling (where implemented)

## 📋 Requirements

Before running PawVenture, make sure you have:

- Windows operating system
- Visual Studio with the **Desktop development with C++** workload
- MSVC C++ compiler
- SFML 3.1
- Git (optional, for cloning the repository)

## 🚀 How to Run the Project

Follow these steps to download, configure, and run PawVenture on your computer.

### Step 1: Clone the Repository

Open Git Bash or the terminal and execute:

```bash
git clone YOUR_REPOSITORY_URL
```

Replace `YOUR_REPOSITORY_URL` with the actual GitHub repository URL.

Alternatively:

1. Open the GitHub repository.
2. Click the **Code** button.
3. Select **Download ZIP**.
4. Extract the downloaded ZIP file.

### Step 2: Open the Project in Visual Studio

1. Open the downloaded project folder.
2. Locate the Visual Studio solution file (`.sln`).
3. Double-click the solution file to open it in Visual Studio.

### Step 3: Install and Configure SFML 3.1

PawVenture uses SFML 3.1, so make sure you have the correct version installed.

Configure SFML in Visual Studio:

1. Open **Project → Properties**.
2. Select the appropriate configuration (Debug or Release).
3. Select the correct platform (usually x64).
4. Navigate to **C/C++ → General → Additional Include Directories**.
5. Add the path to the SFML `include` folder.
6. Navigate to **Linker → General → Additional Library Directories**.
7. Add the path to the SFML `lib` folder.
8. Navigate to **Linker → Input → Additional Dependencies**.
9. Add the SFML libraries required by your project.

Make sure the SFML libraries match your compiler, architecture, and build configuration.

**Important:** The required SFML DLL files must also be available beside the generated executable or through your system's PATH.

### Step 4: Check the Game Assets

PawVenture uses external resources such as:

- Character sprites
- Background images
- Obstacle images
- Fonts
- Background music
- Sound effects

Make sure the `CatRunner_Assets` folder and all other required resource files are included in the downloaded project.

Keep the original folder structure and file names intact because the game uses relative paths to load these resources.

Also, configure Visual Studio's working directory correctly so the game can locate its assets when launched.

### Step 5: Build and Run

1. Open the solution in Visual Studio.
2. Select **Debug** or **Release**.
3. Select the appropriate platform, usually **x64**.
4. Click **Build → Build Solution**.
5. Wait for the build to complete successfully.
6. Click **Local Windows Debugger** or press `F5`.

Your PawVenture game should now launch!

## 🎯 Game Controls

| Key / Input | Action |
|---|---|
| Space | Jump |
| Up Arrow | Jump |
| Down Arrow | Slide |
| P | Pause / Resume |
| Escape | Pause or return to Main Menu |
| Left Mouse Click | Interact with buttons |
| Enter | Confirm player name / menu interaction where applicable |

The game also provides on-screen buttons for important gameplay actions.

## 📁 Project Structure

PawVenture is organized into multiple classes and source files to keep the code modular, readable, and maintainable.

Some of the important components include:

| Component | Responsibility |
|---|---|
| `Game` | Manages game states, events, updates, rendering, and the main game loop. |
| `Cat` | Handles player movement, animation, and character states. |
| `ObjectSpawner` | Manages obstacle spawning. |
| `Obstacles` | Provides shared obstacle functionality. |
| `AudioManager` | Controls background music and sound effects. |
| `Button` | Handles interactive UI buttons and hover effects. |
| `LeaderboardManager` | Manages leaderboard and high-score functionality. |

## 🏗️ Game Architecture

The game uses a state-based structure to manage different screens and gameplay modes.

The main game states include:

- Main Menu
- Level Select
- Settings
- Leaderboard
- Playing
- Paused
- Game Over

Each state has its own interface and interactions, allowing the game to transition between screens smoothly.

## 📌 Important Notes

- **SFML 3.1 is required.** SFML 2.x is not a drop-in replacement.
- Make sure all required assets are included in the repository.
- Configure the correct SFML include and library directories on your own computer.
- Ensure the required DLL files are available when running the executable.
- The project is currently designed for Windows and Visual Studio.

## 👩‍💻 Development

PawVenture was developed as a learning project to explore C++ game development and the SFML multimedia library.

The project focuses on applying object-oriented programming principles, separating responsibilities into different classes, and implementing interactive gameplay systems.

---

## 🐾 Enjoy the Adventure!

**Thanks for checking out PawVenture!**
