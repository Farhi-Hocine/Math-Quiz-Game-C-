
# C++ Math Quiz

### A modular console-based application built around clean code and structured problem-solving.

## Overview

C++ Math Quiz is a console application that generates arithmetic questions based on configurable difficulty levels and mathematical operations.

The application allows users to customize the number of rounds, select a difficulty level, and choose an operation. It then generates random questions, evaluates answers, tracks performance, and displays a final game summary.

Supported operations:
- Addition
- Subtraction
- Multiplication
- Division
- Mixed operations

Supported difficulty levels:
- Easy
- Medium
- Hard
- Mixed difficulty

## Approach & Structure

The application follows a modular design, dividing responsibilities into small, focused functions and structured data types.

### 1. Separation of Responsibilities

Each function handles a specific responsibility, such as:
- Reading and validating player choices.
- Generating random operands and operations.
- Creating quiz rounds.
- Calculating correct answers.
- Validating player responses.
- Displaying round results and the final summary.

### 2. Structured Data Management

The application uses `struct` types to group related information:

- `stPlayerChoices`: Stores the player's game configuration.
- `stQuizInfo`: Represents a generated arithmetic question.
- `stRoundInfo`: Stores information about an individual round and its result.
- `stGameInfo`: Aggregates the overall game results.

### 3. Enumerations

Enums are used to represent predefined states and choices:

- `enDifficultyLevel`
- `enOperationTypes`
- `enAnswerStatus`
- `enGameResult`

This makes the code more readable and avoids relying on unexplained numeric values.

### 4. Reusable Functions

Small functions are used to isolate operations and reduce code duplication.

This approach makes individual components easier to understand, maintain, test, and modify independently.

## Key Outcomes

- Modular function-based design.
- Separation of responsibilities.
- Use of structures and enumerations for organized data management.
- Random question generation.
- Input validation and answer verification.
- Performance tracking and result calculation.
- Console feedback using ANSI color codes.

## What This Is Not

- Not a graphical user interface application.
- Not a complex mathematical engine.
- Not a database-driven system.
- Not designed around advanced object-oriented architecture.

The focus is on structured programming, readable code, and managing application complexity through modular design.

---

**Language:** C++

**Libraries:** `<iostream>`, `<cstdlib>`, `<ctime>`

