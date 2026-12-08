# Connect4FinalProject
Final project for CSC2210


Goal of this project: Working Connect Four Game with both Player and AI ability

We will build a working Connect Four game in C++ with the ability to play against another human being, as well as varying levels of AI difficulty. The AI models will change and act variably depending on the difficulty. The easiest level will be essentially a random AI placement, where it will choose a random column and select to place it's piece there. The next step will be an AI that prioritizes making three in a row and/or blocking player movement. The final and most difficult level will be an AI that implements and minimax algorithm in order to evaluate possible moves and choose the best option. 

The game includes a standard 6x7 board, win/draw detection, move validation, and replayability. The goal is to apply core CSC 2611 concepts such as OOP, inheritance, polymorphism, arrays, recursion, and algorithms, all the while comparing how different AI strategies perform.

## Build and run (CLion)

Requirements: CLion (it includes CMake and a compiler toolchain).

1. Clone the repository (in CLion: File → New → Project from Version Control,
   paste "https://github.com/hahnsemsoe/Connect4FinalProject", and click Clone), or download and unzip it.
2. Open the project folder in CLion. If asked, click "Trust Project".
   CLion loads CMake automatically.
3. In the run dropdown at the top right, choose the target
   [Connect4FinalProject].
4. Click the green Run button. The game appears in the Run panel at the
   bottom. Click inside that panel before typing so your input goes to
   the game.

## Run the tests

Each test is its own target. In the run dropdown, choose one of these and
click Run:

- [test_board]
- [test_human]
- [test_random]
- [test_game]
- [test_tactical]
- [test_minimax]

Each one prints a pass count. All should report that every check passed.