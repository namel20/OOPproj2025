# Level 2 Setup Complete! ✅

I've successfully set up the structure for Level 2 coordinates. Here's what has been implemented:

## ✅ What's Been Done

### 1. **Enemy Reset Functions** ✅
All enemy classes now have `resetLevel2()` functions:
- `Red::resetLevel2()` - in `red.cpp`
- `Pink::resetLevel2()` - in `pink.cpp`
- `Purple::resetLevel2()` - in `purple.cpp`
- `Orange::resetLevel2()` - in `orange.cpp`
- `Blue::resetLevel2()` - in `blue.cpp`

**Location**: Each enemy's `.cpp` file has placeholder coordinates marked with `// CHANGE THESE COORDINATES`

### 2. **Pacman Level 2 Reset** ✅
- `Pacman::resetLevel2()` - in `pacman.cpp`
- `Pacman::setLevel(int level)` - to switch boundaries between levels

**Location**: `pacman.cpp` line ~145

### 3. **Level-Specific Dots** ✅
- `Dot::initializeLevel1Dots()` - 9 dots for Level 1
- `Dot::initializeLevel2Dots()` - 15 dots for Level 2 (currently has placeholder coordinates)

**Location**: `dot.cpp` lines ~68-124

### 4. **Level-Specific Boundaries** ✅
- Boundaries now switch automatically based on current level
- Level 1 boundaries restored from commented code
- Level 2 boundaries have placeholder values marked with `// TODO: Update these`

**Location**: `pacman.cpp` lines ~44-150

### 5. **Level-Specific Win Condition** ✅
- Automatically detects Level 1 (9 dots) vs Level 2 (15 dots)
- Level 2 win condition has placeholder coordinates

**Location**: `dot.cpp` lines ~144-175

### 6. **Automatic Level Switching** ✅
- Game automatically switches from Level 1 to Level 2 when Level 1 is completed
- All positions reset when switching levels

**Location**: `game.cpp` lines ~320-340

## 📝 What You Need to Do

### **Step 1: Set Enemy Starting Positions**

Open each enemy's `.cpp` file and update the coordinates in `resetLevel2()`:

**Files to edit:**
- `red.cpp` - Line ~40
- `pink.cpp` - Line ~40
- `purple.cpp` - Line ~40
- `orange.cpp` - Line ~40
- `blue.cpp` - Line ~40

**Format**: `{texture_x, texture_y, texture_w, texture_h}, {screen_x, screen_y, width, height}`

Example:
```cpp
red = {{596,250,40,37}, {300, 250, 30, 30}}; // Change {300, 250} to your Level 2 position
```

### **Step 2: Set Pacman Starting Position**

**File**: `pacman.cpp` - Line ~145

Update:
```cpp
p = {{305,174,37,40}, {350, 300, 30, 30}}; // Change {350, 300} to your Level 2 start position
```

### **Step 3: Set Dot Positions**

**File**: `dot.cpp` - Lines ~100-119

Update all 15 dot positions in `initializeLevel2Dots()`. Currently has 6 real positions and 9 placeholder examples.

### **Step 4: Set Movement Boundaries**

**File**: `pacman.cpp` - Lines ~52-150

Update the Level 2 boundary checks in `movePacman()`. Look at your `level2.png` image and identify where walls are, then update:
- Up boundaries (lines ~52-60)
- Down boundaries (lines ~65-73)
- Right boundaries (lines ~78-86)
- Left boundaries (lines ~91-99)

### **Step 5: Set Win Condition Position**

**File**: `dot.cpp` - Line ~155

Update:
```cpp
winConditionMet = (pac.pacgetter().moverRect.left > 700 && pac.pacgetter().moverRect.top > 400);
```
Change `700` and `400` to match where the win area is on Level 2.

## 🎮 How It Works

1. **Level 1**: Starts when you click the mouse button
2. **Level 2**: Automatically starts when you collect all 9 dots in Level 1 and reach the win area
3. **Reset on Death**: When Pacman collides with an enemy, he resets to the appropriate level's starting position
4. **Boundaries**: Automatically switch based on current level

## 🔍 Finding Coordinates

1. Open `level2.png` in an image editor
2. Note pixel positions (x, y) where:
   - Enemies should start
   - Pacman should start
   - Dots should be placed
   - Win condition area is located
3. Test in-game and adjust as needed

## 📍 Quick Reference - All Coordinate Locations

| Component | File | Line Range |
|-----------|------|------------|
| Red Enemy | `red.cpp` | ~40 |
| Pink Enemy | `pink.cpp` | ~40 |
| Purple Enemy | `purple.cpp` | ~40 |
| Orange Enemy | `orange.cpp` | ~40 |
| Blue Enemy | `blue.cpp` | ~40 |
| Pacman Start | `pacman.cpp` | ~145 |
| Dots (15 total) | `dot.cpp` | ~100-119 |
| Boundaries | `pacman.cpp` | ~52-150 |
| Win Condition | `dot.cpp` | ~155 |

All placeholder coordinates are marked with `// CHANGE THESE COORDINATES` or `// TODO: Update these`.

Good luck setting up your Level 2! 🎯






