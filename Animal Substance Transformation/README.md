# Animal Substance Transformation System

## Overview

This C++ program simulates a biological system where animals can be transformed using a special substance, inspired by the concept from the movie "Substance". The system manages various animal types in specialized containers with specific rules for transformation, aging, and interactions.

## Problem Description

The system consists of three types of animals (Mouse, Fish, Bird) that can be transformed into "better" versions using a substance. The transformation halves the animal's current age (rounded up). If the substance is applied to a "better" animal, it becomes a Monster that kills all animals in its container.

### Key Rules:

1. **Aging**: Animals live for a maximum of 10 days and die on the 11th day
2. **Transformations**:
   - Normal animal → Better animal (age halved, rounded up)
   - Better animal → Monster (kills all animals in container, moves to Freedom)
   - Better animal → Normal animal (age doubled, may cause immediate death if > 10)
3. **Containers**:
   - `Cage`: For mice and birds only
   - `Aquarium`: For mice and fish only
   - `Freedom`: For all animal types, but no transformations or attacks allowed
4. **Attacks**: Animals can attack each other within the same container (except in Freedom)
5. **Ordering**: Animals are sorted by days lived (ascending), then by name (lexicographical)

## Class Structure

### Animal Hierarchy:

- `Animal` (abstract base class)
  - `Mouse`, `Fish`, `Bird` (normal types)
  - `BetterMouse`, `BetterFish`, `BetterBird` (enhanced types)
  - `Monster` (special type that lives only 1 day)

### Container Classes:

- `Cage<T>`: Template container (specialized to disallow Fish)
- `Aquarium<T>`: Template container (specialized to disallow Bird)
- `Freedom<T>`: Universal container with restricted operations

### Container Registry:

Singleton pattern that manages all container instances in the correct update order.

## Input Format

The input consists of:

1. First line: Number of commands `C`
2. Subsequent `C` lines: One command per line

### Available Commands:

| Command          | Format                                      | Description                                     |
| ---------------- | ------------------------------------------- | ----------------------------------------------- |
| CREATE           | `CREATE <TYPE> <NAME> IN <CONTAINER> <D>`   | Creates animal with given name and age D (1-10) |
| APPLY_SUBSTANCE  | `APPLY_SUBSTANCE <CONTAINER> <TYPE> <POS>`  | Applies substance to animal at position POS     |
| REMOVE_SUBSTANCE | `REMOVE_SUBSTANCE <CONTAINER> <TYPE> <POS>` | Removes substance from animal at position POS   |
| ATTACK           | `ATTACK <CONTAINER> <TYPE> <POS1> <POS2>`   | Animal at POS1 attacks animal at POS2           |
| TALK             | `TALK <CONTAINER> <TYPE> <POS>`             | Animal at POS says its name and age             |
| PERIOD           | `PERIOD`                                    | Advances time by 1 day for all animals          |

### Animal Type Codes:

- `M`: Mouse
- `BM`: BetterMouse
- `F`: Fish
- `BF`: BetterFish
- `B`: Bird
- `BB`: BetterBird

### Container Names:

- `Cage`
- `Aquarium`
- `Freedom`

## Example Usage

### Input:

```
5
CREATE M Sparkle IN Cage 5
CREATE M Sue IN Cage 8
APPLY_SUBSTANCE Cage M 0
TALK Cage BM 0
TALK Cage M 0
```

### Output:

```
My name is Sparkle, days lived: 5
My name is Sue, days lived: 8
My name is Sparkle, days lived: 3
My name is Sue, days lived: 8
```

## Key Features

1. **Type Safety**: Templates ensure animals are placed in appropriate containers
2. **Automatic Sorting**: Animals are automatically reordered after each operation
3. **Monster Handling**: Monster creation triggers automatic killing of all animals in container
4. **Aging System**: Animals die when they reach 11 days old
5. **Error Handling**: Invalid operations produce appropriate error messages
6. **Singleton Pattern**: Container registry ensures unique container instances
7. **Polymorphism**: Virtual functions enable type-specific behavior

## Implementation Details

### Transformations:

- Normal → Better: `new_age = ceil(current_age / 2)`
- Better → Normal: `new_age = current_age × 2` (may cause death if > 10)
- Better → Monster: Kills all animals in container, monster moves to Freedom

### Container Update Order:

1. Cage<Bird>
2. Cage<BetterBird>
3. Cage<Mouse>
4. Cage<BetterMouse>
5. Aquarium<Fish>
6. Aquarium<BetterFish>
7. Aquarium<Mouse>
8. Aquarium<BetterMouse>
9. Freedom<Animal>

### Sorting Criteria:

Animals are sorted by:

1. Days lived (ascending)
2. Name (lexicographical ascending)

## Limitations

1. Animal names must be unique (implied by problem constraints)
2. Maximum age is 10 days
3. No thread safety implemented
4. Input must strictly follow specified format

## Design Patterns Used

1. **Singleton**: ContainerRegistry
2. **Template Method**: Container classes with specialization
3. **Factory Method**: Animal creation via `createAnimal()` function
4. **Strategy**: Different attack behaviors per animal type
5. **Observer**: Period updates across all containers
