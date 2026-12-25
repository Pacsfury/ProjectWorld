# Screens Internal Workings

"Screens" refer to all the different states a game might have, as well as how the game describes and uses them.

## The State Machine

ProjectWorld uses an object-oriented state machine that handles different states with distinct functionalities, following a simple, modular, and flexible layout.

The state machine structure looks like this:

```cpp
class StateMachine {
private:
    std::vector<std::unique_ptr<GameState>> states;
    std::unique_ptr<GameState> newState;
    bool isRemoving = false;
    bool isAdding = false;
    bool isReplacing = false;

public:
    void AddState(std::unique_ptr<GameState> state, bool replacing = true);
    void RemoveState();
    void ProcessStateChanges();
    GameState* GetActiveState();
};
```

Here we can see the basic functions for managing states.

An important function is `ProcessStateChanges()`. This function is called every frame to load and execute the current state.

Each state inherits from `GameState` and overrides these methods to implement its own mechanics:

```cpp
class GameState {
protected:
    GameContext& context;

public:
    GameState(GameContext& ctx) : context(ctx) {}
    virtual ~GameState() = default;

    virtual void onEnter() = 0;
    virtual void onExit() = 0;

    virtual void handleInput(const sf::Event& event) = 0;
    virtual void update(float dt) = 0;
    virtual void render() = 0;
};
```

An important function is `ProcessStateChanges()`. This function is called every frame to apply any pending state transitions (adding, replacing, or removing states) before the main loop runs the active state.

Then, the main game loop can call some functions:

| Function | Purpose |
| :--- | :--- |
| `onEnter` | Called when pushed onto the state stack. |
| `onExit` | Called when popped from the state stack or when another state is pushed over it. |
| `handleInput` | Receives a reference to an `sf::Event` so the state can process input. |
| `update` | Receives delta time (`dt`) and updates the screen's logic. |
| `render` | Should only draw the current state to the screen. |

> [!NOTE]
> `update` should handle the logic, and `render` should handle the drawing. Do not exchange these responsibilities.
