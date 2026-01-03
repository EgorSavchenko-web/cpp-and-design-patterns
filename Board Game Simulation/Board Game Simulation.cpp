// Standard library includes for I/O, containers, and string handling
#include <iostream>
#include <vector>
#include <map>
#include <tuple>
#include <algorithm>
#include <string>
#include <typeinfo>
using namespace std;


// ==================================================================================
// Represents a position on the N×N game board.
// This struct encapsulates two-dimensional board coordinates.
// It includes overloaded operators for equality and ordering, which are used in
// comparisons (e.g., when storing in a map or checking if positions match).
// ==================================================================================
struct Position {
    int x, y;
    Position(int xCoord, int yCoord) : x(xCoord), y(yCoord) {}
    bool operator==(const Position& other) const { return x == other.x && y == other.y; }
    bool operator<(const Position& other) const { return (x < other.x) || (x == other.x && y < other.y); }
};

// ==================================================================================
// State Pattern (unchanged)
// ==================================================================================

// Abstract base class for figure movement states.
// Implements the State Pattern to allow figures to change their movement behavior dynamically.
class State {
public:
    virtual ~State() = default;
    // Switches between different movement modes (e.g., NORMAL and ATTACKING)
    virtual State* switchMode() const = 0;
    // Returns a list of valid moves for a given board position based on the current style.
    virtual vector<Position> listValidMoves(Position pos) const = 0;
    // Provides a string representation of the current state's identity.
    virtual string identify() const = 0;
};

// ==================================================================================
// Normal State Implementation.
// Figures in NormalState move to adjacent cells (Von Neumann neighborhood).
// This state is implemented as a singleton to ensure a single instance is used throughout.
// ==================================================================================
class NormalState : public State {
public:
    static NormalState* instance() { static NormalState singleton; return &singleton; }
    // Switches the behavior to AttackingState.
    State* switchMode() const override;
    // Returns valid moves: up, down, left, right.
    vector<Position> listValidMoves(Position pos) const override {
        return { Position(pos.x - 1, pos.y), Position(pos.x + 1, pos.y),
                 Position(pos.x, pos.y - 1), Position(pos.x, pos.y + 1) };
    }
    // Provides the state's identifier.
    string identify() const override { return "NORMAL"; }
private:
    NormalState() {}  // Private constructor enforces singleton use.
};

// ==================================================================================
// Attacking State Implementation.
// Figures in AttackingState move two steps orthogonally or one step diagonally.
// Also a singleton to maintain a single instance across the application.
// ==================================================================================
class AttackingState : public State {
public:
    static AttackingState* instance() { static AttackingState singleton; return &singleton; }
    // Switches back to NormalState.
    State* switchMode() const override;
    // Returns valid moves combining two-step and diagonal moves.
    vector<Position> listValidMoves(Position pos) const override {
        return { Position(pos.x - 2, pos.y), Position(pos.x + 2, pos.y),
                 Position(pos.x, pos.y - 2), Position(pos.x, pos.y + 2),
                 Position(pos.x - 1, pos.y - 1), Position(pos.x - 1, pos.y + 1),
                 Position(pos.x + 1, pos.y - 1), Position(pos.x + 1, pos.y + 1) };
    }
    // Provides the state's identifier.
    string identify() const override { return "ATTACKING"; }
private:
    AttackingState() {}  // Private constructor to enforce singleton pattern.
};

// ==================================================================================
// State Transition Definitions
// ==================================================================================

// Switch from NORMAL to ATTACKING:
State* NormalState::switchMode() const { return AttackingState::instance(); }
// Switch from ATTACKING to NORMAL:
State* AttackingState::switchMode() const { return NormalState::instance(); }

// ==================================================================================
// Composite Pattern: Common Component Interface
// ==================================================================================

// Define a common interface for both leaf and composite objects.
// This allows both individual figures and teams (collections of figures) to be treated uniformly.
class Component {
public:
    virtual ~Component() = default;
    // Returns the component's identifier (e.g., a figure's label or a team's name).
    virtual string getIdentifier() const = 0;
    // Default implementations for operations that composites may override.
    virtual void add(Component* /*comp*/) {}
    virtual const vector<Component*>& getChildren() const {
        static vector<Component*> empty;
        return empty;
    }
};

// ==================================================================================
// Leaf: Figure (a Component)
// ==================================================================================

// Represents a game figure with properties for color, position, and behavior.
class Figure : public Component {
public:
    enum class Color { GREEN, RED };
private:
    Color figureColor;
    string identifier;           // For example, "GREEN", "RED", or "GREENCLONE".
    Position pos;                // Current position on the board.
    State* behavior;             // Current movement style (NORMAL or ATTACKING).
    bool active;                 // Indicates whether the figure is alive.
    bool duplicated;             // Tracks if the figure has already been cloned.
    // The squad pointer ties the figure to its team (composite object).
    class Team* squad;
public:
    Figure(Color col, string id, Position location, class Team* group)
        : figureColor(col), identifier(id), pos(location), behavior(NormalState::instance()),
          active(true), duplicated(false), squad(group) {}
    ~Figure() {}

    // Implements the Component interface:
    string getIdentifier() const override { return identifier; }

    // Accessors for key properties.
    Position getLocation() const { return pos; }
    bool isActive() const { return active; }
    Color getFigureColor() const { return figureColor; }
    bool wasDuplicated() const { return duplicated; }
    class Team* getSquad() const { return squad; }
    string getBehaviorName() const { return behavior->identify(); }

    // Modifies the figure's state.
    void deactivate() { active = false; }            // Mark as killed.
    void alterBehavior() { behavior = behavior->switchMode(); } // Toggle movement style.
    vector<Position> fetchValidMoves() const { return behavior->listValidMoves(pos); }
    void markAsDuplicated() { duplicated = true; }
    void relocate(Position newPos) { pos = newPos; }
};

// ==================================================================================
// Composite: Team (also a Component)
// ==================================================================================

// Represents a team (or squad) of figures that utilizes the Composite pattern
// to treat the team as a single component while managing multiple figures.
class Team : public Component {
public:
    enum class TeamColor { GREEN, RED };
private:
    TeamColor teamColor;
    // Stores child components, which in this game are figures.
    vector<Component*> members;
public:
    Team(TeamColor col) : teamColor(col) {}
    // Returns the team's identifier (e.g., "GREENTEAM" or "REDTEAM").
    string getIdentifier() const override {
        return (teamColor == TeamColor::GREEN) ? "GREENTEAM" : "REDTEAM";
    }
    // Composite operations:
    void add(Component* member) override {
        members.push_back(member);
    }
    const vector<Component*>& getChildren() const override { return members; }
    // Additional team-specific logic:
    // Ensures a team can allow duplication only if less than two figures exist.
    bool allowDuplication() const { return members.size() < 2; }
    TeamColor getTeamColor() const { return teamColor; }
};

// ==================================================================================
// Game, Action Execution, and Main
// ==================================================================================

class Game {
private:
    static Game singleton;                           // Singleton instance of the game.
    int gridSize;                                    // Dimensions for the N×N board.
    Team greenSquad;                                 // Green team composite.
    Team redSquad;                                   // Red team composite.
    map<Position, int> coinLocations;                // Map of coin positions and their values.
    vector<pair<string, string>> actionList;         // List of actions to execute (unit identifier and command).
    int greenPoints = 0;                             // Score for the green team.
    int redPoints = 0;                               // Score for the red team.
    // Private constructor enforces singleton pattern.
    Game() : greenSquad(Team::TeamColor::GREEN), redSquad(Team::TeamColor::RED) {}
public:
    // Provides access to the unique instance of Game.
    static Game& access() { return singleton; }
    Game(const Game&) = delete;
    void operator=(const Game&) = delete;

    // Sets up the game board, figures, coins, and actions.
    void setup(int size, Position greenStart, Position redStart,
               const vector<tuple<int, int, int>>& coinData,
               const vector<pair<string, string>>& actions) {
        gridSize = size;
        // Create and add figures to their respective teams.
        Figure* greenUnit = new Figure(Figure::Color::GREEN, "GREEN", greenStart, &greenSquad);
        greenSquad.add(greenUnit);
        Figure* redUnit = new Figure(Figure::Color::RED, "RED", redStart, &redSquad);
        redSquad.add(redUnit);
        // Populate coin data on the board.
        for (const auto& coin : coinData) {
            coinLocations[Position(get<0>(coin), get<1>(coin))] = get<2>(coin);
        }
        // Record the list of actions for later execution.
        actionList = actions;
    }

    int getGridSize() const { return gridSize; }
    const map<Position, int>& getCoinLocations() const { return coinLocations; }

    // Helper: Finds an active figure by its identifier (ID) from either team.
    Figure* locateFigure(const string& id) {
        // Search within green team.
        for (Component* comp : greenSquad.getChildren()) {
            Figure* fig = dynamic_cast<Figure*>(comp);
            if (fig && fig->getIdentifier() == id && fig->isActive())
                return fig;
        }
        // Search within red team.
        for (Component* comp : redSquad.getChildren()) {
            Figure* fig = dynamic_cast<Figure*>(comp);
            if (fig && fig->getIdentifier() == id && fig->isActive())
                return fig;
        }
        return nullptr;
    }

    // Executes a pre-defined list of actions.
    // This method handles state changes, moves, cloning, and validating actions.
    void executeActions() {
        for (const auto& [unitName, command] : actionList) {
            // Locate the figure corresponding to the given identifier.
            Figure* unit = locateFigure(unitName);
            if (!unit) {
                cout << "INVALID ACTION" << endl;
                continue;
            }
            if (command == "STYLE") {
                // Change movement style using the State pattern.
                unit->alterBehavior();
                cout << unit->getIdentifier() << " CHANGED STYLE TO " << unit->getBehaviorName() << endl;
            } else if (command == "COPY") { // Cloning action
                Position current = unit->getLocation();
                // Validate cloning conditions:
                // 1. If position coordinates are equal (special domain rule).
                // 2. If the figure has already been cloned.
                // 3. If the team disallows duplication based on size.
                // 4. If there is a coin at the mirrored position.
                if (current.x == current.y || unit->wasDuplicated() || !unit->getSquad()->allowDuplication() ||
                    coinLocations.count(Position(current.y, current.x))) {
                    cout << "INVALID ACTION" << endl; continue;
                }
                // Calculate the clone's new position (mirrored coordinates).
                Position clonePos(current.y, current.x);
                bool isOccupied = false;
                // Ensure the clone position is not occupied by any green unit.
                for (Component* comp : greenSquad.getChildren()) {
                    Figure* f = dynamic_cast<Figure*>(comp);
                    if (f && f->isActive() && f->getLocation() == clonePos) {
                        isOccupied = true;
                        break;
                    }
                }
                // Check occupancy for red team as well.
                if (!isOccupied) {
                    for (Component* comp : redSquad.getChildren()) {
                        Figure* f = dynamic_cast<Figure*>(comp);
                        if (f && f->isActive() && f->getLocation() == clonePos) {
                            isOccupied = true;
                            break;
                        }
                    }
                }
                if (isOccupied) {
                    cout << "INVALID ACTION" << endl;
                    continue;
                }
                // Determine clone identifier based on team color.
                string cloneId = (unit->getFigureColor() == Figure::Color::GREEN) ? "GREENCLONE" : "REDCLONE";
                Figure* clone = new Figure(unit->getFigureColor(), cloneId, clonePos, unit->getSquad());
                clone->markAsDuplicated();
                unit->getSquad()->add(clone);
                // Mark the original as having been duplicated.
                unit->markAsDuplicated();
                cout << unit->getIdentifier() << " CLONED TO " << clonePos.x << " " << clonePos.y << endl;
            } else if (command == "UP" || command == "DOWN" || command == "LEFT" || command == "RIGHT") {
                // Process movement commands.
                vector<Position> validMoves = unit->fetchValidMoves();
                int dx = 0, dy = 0;
                // Determine movement distance based on current movement mode.
                int distance = (unit->getBehaviorName() == "ATTACKING") ? 2 : 1;
                if (command == "UP") dx = -distance;
                else if (command == "DOWN") dx = distance;
                else if (command == "LEFT") dy = -distance;
                else if (command == "RIGHT") dy = distance;
                Position current = unit->getLocation();
                Position newPos(current.x + dx, current.y + dy);
                bool moveAllowed = false;
                // Check if the calculated new position is among the valid moves.
                for (const Position& option : validMoves) {
                    if (option == newPos) {
                        moveAllowed = true;
                        break;
                    }
                }
                // Verify boundaries of the game board.
                if (!moveAllowed || newPos.x < 1 || newPos.x > gridSize || newPos.y < 1 || newPos.y > gridSize) {
                    cout << "INVALID ACTION" << endl;
                    continue;
                }
                Figure* target = nullptr;
                // Check if any active figure occupies the target position within green team.
                for (Component* comp : greenSquad.getChildren()) {
                    Figure* f = dynamic_cast<Figure*>(comp);
                    if (f && f->isActive() && f->getLocation() == newPos) {
                        target = f;
                        break;
                    }
                }
                // Check red team if still not found.
                if (!target) {
                    for (Component* comp : redSquad.getChildren()) {
                        Figure* f = dynamic_cast<Figure*>(comp);
                        if (f && f->isActive() && f->getLocation() == newPos) {
                            target = f;
                            break;
                        }
                    }
                }
                if (target) {
                    // Friendly fire check: figures cannot move onto a position occupied by a teammate.
                    if (target->getFigureColor() == unit->getFigureColor()) {
                        cout << "INVALID ACTION" << endl;
                        continue;
                    } else {
                        // Capture action: figure eliminates an opponent at the new position.
                        target->deactivate();
                        cout << unit->getIdentifier() << " MOVED TO " << newPos.x << " " << newPos.y
                             << " AND KILLED " << target->getIdentifier() << endl;
                        unit->relocate(newPos);
                        continue;
                    }
                }
                // Normal move: update position and check for coins at the new location.
                unit->relocate(newPos);
                int coinValue = 0;
                if (coinLocations.count(newPos)) {
                    coinValue = coinLocations[newPos];
                    if (unit->getFigureColor() == Figure::Color::GREEN)
                        greenPoints += coinValue;
                    else
                        redPoints += coinValue;
                    coinLocations.erase(newPos); // Remove coin after collection.
                }
                if (coinValue > 0) {
                    cout << unit->getIdentifier() << " MOVED TO " << newPos.x << " " << newPos.y
                         << " AND COLLECTED " << coinValue << endl;
                } else {
                    cout << unit->getIdentifier() << " MOVED TO " << newPos.x << " " << newPos.y << endl;
                }
            } else {
                // If no valid command is matched, output an invalid action message.
                cout << "INVALID ACTION" << endl;
            }
        }
        // After all actions have been executed, determine the winning team based on score.
        if (greenPoints > redPoints) {
            cout << "GREEN TEAM WINS. SCORE " << greenPoints << " " << redPoints << endl;
        } else if (redPoints > greenPoints) {
            cout << "RED TEAM WINS. SCORE " << greenPoints << " " << redPoints << endl;
        } else {
            cout << "TIE. SCORE " << greenPoints << " " << redPoints << endl;
        }
    }
};

Game Game::singleton; // Defines the single game instance.

// ==================================================================================
// Main function to read input and run the game.
// ==================================================================================
int main() {
    int N, X1, Y1, X2, Y2, M, P;
    cin >> N >> X1 >> Y1 >> X2 >> Y2 >> M;
    vector<tuple<int, int, int>> coins;
    for (int i = 0; i < M; ++i) {
        int X, Y, V;
        cin >> X >> Y >> V;
        coins.emplace_back(X, Y, V);
    }
    cin >> P;
    vector<pair<string, string>> actions;
    for (int i = 0; i < P; ++i) {
        string figure, action;
        cin >> figure >> action;
        actions.emplace_back(figure, action);
    }
    // Set up the game with board dimensions, starting positions, coin data, and actions.
    Game& game = Game::access();
    game.setup(N, Position(X1, Y1), Position(X2, Y2), coins, actions);
    // Execute the list of actions and output game events.
    game.executeActions();
    return 0;
}