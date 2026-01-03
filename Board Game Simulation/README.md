# Board Game Simulation - Team Strategy Game

## Overview

This C++ program simulates a strategic board game between two teams (Green and Red) competing to collect coins on an N×N board. The game features dynamic movement styles, cloning mechanics, and strategic combat, implementing multiple design patterns to create an extensible and maintainable architecture.

## Problem Description

The game simulates a turn-based strategy where two teams (Green and Red) control figures that move across a board to collect coins. Each team starts with one figure and can expand their forces through cloning. The goal is to maximize the team's score by collecting coins while potentially eliminating opponent figures.

### Key Game Mechanics:

1. **Movement Styles**:
   - **NORMAL**: Figures move to adjacent cells (up, down, left, right - Von Neumann neighborhood)
   - **ATTACKING**: Figures move two cells orthogonally or one cell diagonally
2. **Actions Available**:
   - **Movement**: Move a figure to an adjacent cell (style-dependent)
   - **Cloning**: Create a copy of a figure (with restrictions)
   - **Style Change**: Switch between NORMAL and ATTACKING movement modes
3. **Combat**: Moving onto an opponent's cell eliminates that figure
4. **Scoring**: Collect coins by moving onto their cells
5. **Cloning Rules**:
   - Only original figures can be cloned (clones cannot be cloned)
   - Maximum two figures per team
   - Cannot clone if on diagonal (X = Y)
   - Target position must be empty (no figures or coins)

## Design Patterns Implemented

### 1. **State Pattern** (Behavioral)

- **Purpose**: Dynamically change figure movement behavior
- **Implementation**:
  - `State` abstract base class
  - Concrete states: `NormalState` and `AttackingState`
  - Each state defines its own movement rules and state transitions
- **Benefit**: Clean separation of movement logic, easy addition of new movement styles

### 2. **Singleton Pattern** (Creational)

- **Purpose**: Ensure single instances of critical game components
- **Implementation**:
  - `Game` class as singleton (one game instance)
  - State classes (`NormalState`, `AttackingState`) as singletons
- **Benefit**: Controlled access to global game state, prevents multiple game instances

### 3. **Composite Pattern** (Structural)

- **Purpose**: Treat individual figures and teams uniformly
- **Implementation**:
  - `Component` abstract interface
  - Leaf: `Figure` (individual game pieces)
  - Composite: `Team` (collection of figures)
- **Benefit**: Simplifies team management, enables uniform operations on individual and grouped figures

## Class Structure

### Core Classes:

- **`Position`**: Represents board coordinates with comparison operators
- **`State`**: Abstract base for movement behavior (State Pattern)
- **`NormalState`**: Implements Von Neumann neighborhood movement
- **`AttackingState`**: Implements extended movement patterns
- **`Component`**: Interface for Composite Pattern
- **`Figure`**: Represents a game figure with position, color, and state
- **`Team`**: Manages a collection of figures (Composite Pattern)
- **`Game`**: Main game controller (Singleton Pattern)

### Key Methods:

- **Movement**: `fetchValidMoves()` returns style-dependent possible moves
- **State Transition**: `alterBehavior()` switches between movement styles
- **Cloning**: Validates and executes figure duplication
- **Action Execution**: Processes game commands with validation

## Input Format

The program reads from standard input in the following format:

1. **Board Size**: `N` (5 ≤ N ≤ 50)
2. **Green Figure Start**: `X1 Y1` (coordinates)
3. **Red Figure Start**: `X2 Y2` (coordinates)
4. **Number of Coins**: `M` (1 ≤ M ≤ 200)
5. **Coin Data**: `M` lines of `X Y V` (coordinates and value)
6. **Number of Actions**: `P` (1 ≤ P ≤ 100)
7. **Action List**: `P` lines of `FIGURE ACTION`

### Figure Identifiers:

- `GREEN`: Original green figure
- `RED`: Original red figure
- `GREENCLONE`: Cloned green figure
- `REDCLONE`: Cloned red figure

### Action Types:

- `UP`, `DOWN`, `LEFT`, `RIGHT`: Movement commands
- `COPY`: Clone the figure
- `STYLE`: Switch movement style

## Output Format

### Action Responses:

- **Successful Move**: `FIGURE MOVED TO X Y`
- **Move with Coin Collection**: `FIGURE MOVED TO X Y AND COLLECTED VALUE`
- **Move with Elimination**: `FIGURE MOVED TO X Y AND KILLED OPPONENT`
- **Successful Cloning**: `FIGURE CLONED TO X Y`
- **Style Change**: `FIGURE CHANGED STYLE TO STYLE_NAME`
- **Invalid Action**: `INVALID ACTION`

### Game Conclusion:

- `GREEN TEAM WINS. SCORE GREEN_SCORE RED_SCORE`
- `RED TEAM WINS. SCORE GREEN_SCORE RED_SCORE`
- `TIE. SCORE GREEN_SCORE RED_SCORE`

## Example Input/Output

### Input:

```
5
1 1
5 5
2
2 2 10
4 4 20
4
GREEN RIGHT
RED LEFT
GREEN COPY
RED STYLE
```

### Output:

```
GREEN MOVED TO 1 2
RED MOVED TO 5 4
GREEN CLONED TO 2 1
RED CHANGED STYLE TO ATTACKING
GREEN TEAM WINS. SCORE 0 0
```

## Key Features

1. **Dynamic Behavior**: Figures can switch between movement styles during gameplay
2. **Team Management**: Composite pattern allows uniform handling of individual and multiple figures
3. **Restricted Cloning**: Enforces game rules for figure duplication
4. **Combat System**: Figures eliminate opponents by moving onto their positions
5. **Coin Collection**: Automatic scoring when figures land on coin positions
6. **Boundary Checking**: Validates all moves against board boundaries
7. **Action Validation**: Checks all game rules before executing actions

## Limitations and Assumptions

1. **Input Validation**: Assumes properly formatted input (as per problem guarantees)
2. **Maximum Figures**: Each team limited to 2 figures (original + clone)
3. **Board Size**: Fixed between 5×5 and 50×50
4. **Turn Order**: Green team always moves first in action sequence
5. **Diagonal Restriction**: No cloning allowed from diagonal positions
