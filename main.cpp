#include <iostream>
#include <deque>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <sstream>

// Platform-specific includes
#ifdef _WIN32
    #include <windows.h>
    #include <conio.h>
#else
    #include <termios.h>
    #include <unistd.h>
    #include <sys/ioctl.h>
#endif

using namespace std;

// Constants
const int GRID_SIZE = 20;
const int INITIAL_SNAKE_LENGTH = 3;

// Direction enumeration
enum Direction { UP, DOWN, LEFT, RIGHT };

// Position structure
struct Position {
    int x, y;
    Position(int _x = 0, int _y = 0) : x(_x), y(_y) {}
    bool operator==(const Position& other) const {
        return x == other.x && y == other.y;
    }
};

// Platform-specific terminal control functions
#ifdef _WIN32
    void clearScreen() {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        COORD coordScreen = {0, 0};
        DWORD cCharsWritten;
        CONSOLE_SCREEN_BUFFER_INFO csbi;
        DWORD dwConSize;
        
        GetConsoleScreenBufferInfo(hConsole, &csbi);
        dwConSize = csbi.dwSize.X * csbi.dwSize.Y;
        
        FillConsoleOutputCharacter(hConsole, (TCHAR)' ', dwConSize, coordScreen, &cCharsWritten);
        GetConsoleScreenBufferInfo(hConsole, &csbi);
        FillConsoleOutputAttribute(hConsole, csbi.wAttributes, dwConSize, coordScreen, &cCharsWritten);
        SetConsoleCursorPosition(hConsole, coordScreen);
    }
    
    void moveCursorToHome() {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        COORD coordScreen = {0, 0};
        SetConsoleCursorPosition(hConsole, coordScreen);
    }
    
    void hideCursor() {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_CURSOR_INFO cursorInfo;
        GetConsoleCursorInfo(hConsole, &cursorInfo);
        cursorInfo.bVisible = FALSE;
        SetConsoleCursorInfo(hConsole, &cursorInfo);
    }
    
    void showCursor() {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_CURSOR_INFO cursorInfo;
        GetConsoleCursorInfo(hConsole, &cursorInfo);
        cursorInfo.bVisible = TRUE;
        SetConsoleCursorInfo(hConsole, &cursorInfo);
    }
    
    int kbhit() {
        return _kbhit();
    }
    
    char getCharacter() {
        return _getch();
    }
    
    char getArrowKey() {
        char c = getCharacter();
        
        // Arrow keys in Windows send 224 (0xE0) or 0 followed by key code
        if (c == 0 || c == -32) {  // 224 as signed char is -32
            c = _getch();
            switch (c) {
                case 72: return 'I';  // Up arrow
                case 80: return 'K';  // Down arrow
                case 77: return 'L';  // Right arrow
                case 75: return 'J';  // Left arrow
            }
        }
        
        return c;
    }
    
    void sleepMs(int ms) {
        Sleep(ms);
    }
    
    void setupConsole() {
        // Set UTF-8 code page for emojis
        SetConsoleOutputCP(CP_UTF8);
        hideCursor();
    }
    
    void cleanupConsole() {
        showCursor();
        clearScreen();
    }
#else
    struct termios orig_termios;
    
    void disableRawMode() {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &orig_termios);
    }
    
    void enableRawMode() {
        tcgetattr(STDIN_FILENO, &orig_termios);
        atexit(disableRawMode);
        
        struct termios raw = orig_termios;
        raw.c_lflag &= ~(ECHO | ICANON);
        raw.c_cc[VMIN] = 0;
        raw.c_cc[VTIME] = 0;
        
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
    }
    
    void clearScreen() {
        cout << "\033[2J\033[H";
    }
    
    void moveCursorToHome() {
        cout << "\033[H";
    }
    
    void hideCursor() {
        cout << "\033[?25l";
    }
    
    void showCursor() {
        cout << "\033[?25h";
    }
    
    int kbhit() {
        int bytesWaiting;
        ioctl(STDIN_FILENO, FIONREAD, &bytesWaiting);
        return bytesWaiting;
    }
    
    char getCharacter() {
        char c;
        if (read(STDIN_FILENO, &c, 1) == 1) return c;
        return 0;
    }
    
    char getArrowKey() {
        char c = getCharacter();
        
        if (c == 27) {  // ESC
            char seq[2];
            
            if (read(STDIN_FILENO, &seq[0], 1) != 1) return c;
            if (read(STDIN_FILENO, &seq[1], 1) != 1) return c;
            
            if (seq[0] == '[') {
                switch (seq[1]) {
                    case 'A': return 'I';  // Up arrow
                    case 'B': return 'K';  // Down arrow
                    case 'C': return 'L';  // Right arrow
                    case 'D': return 'J';  // Left arrow
                }
            }
        }
        
        return c;
    }
    
    void sleepMs(int ms) {
        usleep(ms * 1000);
    }
    
    void setupConsole() {
        enableRawMode();
        hideCursor();
    }
    
    void cleanupConsole() {
        showCursor();
        clearScreen();
    }
#endif

// Food Class
class Food {
private:
    Position pos;
public:
    Food() { spawn(); }
    
    void spawn() {
        pos.x = rand() % GRID_SIZE;
        pos.y = rand() % GRID_SIZE;
    }
    
    Position getPosition() const { return pos; }
};

// Snake Class
class Snake {
private:
    deque<Position> body;
    Direction dir;
    bool growing;
    
public:
    Snake(int startX = GRID_SIZE / 2, int startY = GRID_SIZE / 2, Direction startDir = RIGHT)
        : dir(startDir), growing(false) {
        for (int i = 0; i < INITIAL_SNAKE_LENGTH; i++) {
            switch (startDir) {
                case RIGHT: body.push_back(Position(startX - i, startY)); break;
                case LEFT:  body.push_back(Position(startX + i, startY)); break;
                case DOWN:  body.push_back(Position(startX, startY - i)); break;
                case UP:    body.push_back(Position(startX, startY + i)); break;
            }
        }
    }
    
    void setDirection(Direction newDir) {
        if ((dir == UP && newDir != DOWN) ||
            (dir == DOWN && newDir != UP) ||
            (dir == LEFT && newDir != RIGHT) ||
            (dir == RIGHT && newDir != LEFT)) {
            dir = newDir;
        }
    }
    
    void move() {
        Position head = body.front();
        
        switch (dir) {
            case UP:    head.y--; break;
            case DOWN:  head.y++; break;
            case LEFT:  head.x--; break;
            case RIGHT: head.x++; break;
        }
        
        body.push_front(head);
        
        if (!growing) {
            body.pop_back();
        } else {
            growing = false;
        }
    }
    
    void grow() { growing = true; }
    
    Position getHead() const { return body.front(); }
    
    bool checkSelfCollision() const {
        Position head = body.front();
        for (size_t i = 1; i < body.size(); i++) {
            if (body[i] == head) return true;
        }
        return false;
    }
    
    bool isOnPosition(const Position& pos) const {
        for (const auto& segment : body) {
            if (segment == pos) return true;
        }
        return false;
    }
};

// Player Class — one snake plus the score it has earned
struct Player {
    Snake snake;
    int score;
    Player(int startX = GRID_SIZE / 2, int startY = GRID_SIZE / 2, Direction startDir = RIGHT)
        : snake(startX, startY, startDir), score(0) {}
};

// GameBoard Class
class GameBoard {
private:
    vector<Player> players;
    vector<bool> deadPlayers;
    Food food;
    int highScore;
    bool gameOver;
    mutable bool firstRender;

    // The one place that decides how many snakes there are and where they start.
    void spawnPlayers() {
        players.clear();
        players.push_back(Player(GRID_SIZE / 2 - 4, GRID_SIZE / 2, RIGHT));  // Player 1 (arrows)
        players.push_back(Player(GRID_SIZE / 2 + 4, GRID_SIZE / 2, LEFT));   // Player 2 (WASD)
        deadPlayers.assign(players.size(), false);
    }

    void loadHighScore() {
        ifstream file("highscore.txt");
        if (file.is_open()) {
            file >> highScore;
            file.close();
        } else {
            highScore = 0;
        }
    }

    void saveHighScore() {
        int best = 0;
        for (const auto& p : players) {
            if (p.score > best) best = p.score;
        }
        if (best > highScore) {
            highScore = best;
            ofstream file("highscore.txt");
            if (file.is_open()) {
                file << highScore;
                file.close();
            }
        }
    }

    bool foodOnAnySnake() const {
        for (const auto& p : players) {
            if (p.snake.isOnPosition(food.getPosition())) return true;
        }
        return false;
    }

    void ensureFoodNotOnSnake() {
        while (foodOnAnySnake()) {
            food.spawn();
        }
    }

    const char* cellSymbol(int x, int y) const {
        Position current(x, y);
        for (const auto& p : players) {
            if (p.snake.getHead() == current) return "🐍";
        }
        for (const auto& p : players) {
            if (p.snake.isOnPosition(current)) return "🔵";
        }
        if (food.getPosition() == current) return "🍎";
        return "▒▒";
    }

public:
    GameBoard() : gameOver(false), firstRender(true) {
        spawnPlayers();
        loadHighScore();
        ensureFoodNotOnSnake();
    }
    
    void handleInput(char input) {
        switch (input) {
            case 'I': players[0].snake.setDirection(UP); break;
            case 'K': players[0].snake.setDirection(DOWN); break;
            case 'J': players[0].snake.setDirection(LEFT); break;
            case 'L': players[0].snake.setDirection(RIGHT); break;
            case 'w': case 'W': players[1].snake.setDirection(UP); break;
            case 's': case 'S': players[1].snake.setDirection(DOWN); break;
            case 'a': case 'A': players[1].snake.setDirection(LEFT); break;
            case 'd': case 'D': players[1].snake.setDirection(RIGHT); break;
        }
    }

    void update() {
        if (gameOver) return;

        for (auto& p : players) {
            p.snake.move();
        }

        deadPlayers.assign(players.size(), false);
        for (size_t i = 0; i < players.size(); i++) {
            Position head = players[i].snake.getHead();
            if (head.x < 0 || head.x >= GRID_SIZE ||
                head.y < 0 || head.y >= GRID_SIZE) {
                deadPlayers[i] = true;
            }
            if (players[i].snake.checkSelfCollision()) {
                deadPlayers[i] = true;
            }
            for (size_t j = 0; j < players.size(); j++) {
                if (i != j && players[j].snake.isOnPosition(head)) {
                    deadPlayers[i] = true;
                }
            }
        }

        for (bool dead : deadPlayers) {
            if (dead) gameOver = true;
        }
        if (gameOver) {
            saveHighScore();
            return;
        }

        for (auto& p : players) {
            if (p.snake.getHead() == food.getPosition()) {
                p.snake.grow();
                p.score += 10;
                food.spawn();
                ensureFoodNotOnSnake();
                break;
            }
        }
    }
    
    void render() const {
        // Build complete frame in buffer
        ostringstream buffer;

        if (gameOver) {
            // When game over, clear screen completely and show only game over screen
            if (firstRender || true) {  // Always clear on game over
                clearScreen();
                firstRender = false;
            }
           #ifdef _WIN32
                system("cls");
            #else
                system("clear");
            #endif
            buffer << "\n\n\n\n\n\n\n\n\n";
            buffer << "    ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\n";
            buffer << "    ┃  ▓▒░   💥 G A M E   O V E R 💥   ░▒▓   ┃\n";
            buffer << "    ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\n";
            buffer << "                                            \n";
            buffer << "          🏆 P1 Score: " << players[0].score << "   P2 Score: " << players[1].score << "        \n";
            buffer << "          ⭐ High Score:  " << highScore << "                 \n";
            buffer << "                                             \n";
            {
                int alive = 0, survivor = -1;
                for (size_t i = 0; i < players.size(); i++) {
                    if (i < deadPlayers.size() && !deadPlayers[i]) { alive++; survivor = (int)i; }
                }
                if (alive == 0) {
                    buffer << "          🤝 Both snakes crashed - draw!         \n";
                } else {
                    buffer << "          🏁 Player " << (survivor + 1) << " wins!                 \n";
                }
            }
            buffer << "                                             \n";
            buffer << "    ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\n";
            buffer << "    ┃                                        ┃\n";
            buffer << "    ┃     🔄 R - Restart    ❌ Q - Quit      ┃\n";
            buffer << "    ┃                                        ┃\n";
            buffer << "    ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\n";
            buffer << "\n\n\n\n\n\n\n\n\n";
        } else {
            if (firstRender) {
                clearScreen();
                firstRender = false;
            }
            moveCursorToHome();

            // Show normal game board
            buffer << "\n    ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\n";
            buffer << "    ┃         ** SNAKE GAME **              ┃\n";
            buffer << "    ┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫\n";
            buffer << "       P1: " << players[0].score << "  |  P2: " << players[1].score << "  |  High: " << highScore << "     \n";
            buffer << "    ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\n\n";

            // Game board with controls side by side
            buffer << "    ┏";
            for (int i = 0; i < GRID_SIZE * 2; i++) buffer << "━";
            buffer << "┓    ┏━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┓\n";

            // First row with controls header
            buffer << "    ┃";
            for (int x = 0; x < GRID_SIZE; x++) buffer << cellSymbol(x, 0);
            buffer << "┃    ┃         🎮 CONTROLS           ┃\n";

            // Second row
            buffer << "    ┃";
            for (int x = 0; x < GRID_SIZE; x++) buffer << cellSymbol(x, 1);
            buffer << "┃    ┣━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┫\n";

            // Rows 3-8 (showing keyboard)
            for (int y = 2; y < 8; y++) {
                buffer << "    ┃";
                for (int x = 0; x < GRID_SIZE; x++) buffer << cellSymbol(x, y);
                buffer << "┃    ┃";

                // Add control text based on row
                switch(y) {
                    case 2: buffer << "                               ┃\n"; break;
                    case 3: buffer << "    ┌───┐            ┌───┐     ┃\n"; break;
                    case 4: buffer << "    │ W │            │ ↑ │     ┃\n"; break;
                    case 5: buffer << " ┌──┼───┼──┐      ┌──┼───┼──┐  ┃\n"; break;
                    case 6: buffer << " │A │ S │ D│      │← │ ↓ │ →│  ┃\n"; break;
                    case 7: buffer << " └──┴───┴──┘      └──┴───┴──┘  ┃\n"; break;
                }
            }

            // Row 9
            buffer << "    ┃";
            for (int x = 0; x < GRID_SIZE; x++) buffer << cellSymbol(x, 8);
            buffer << "┃    ┃                               ┃\n";

            // Row 10
            buffer << "    ┃";
            for (int x = 0; x < GRID_SIZE; x++) buffer << cellSymbol(x, 9);
            buffer << "┃    ┃                               ┃\n";

            // Remaining rows (11-19)
            for (int y = 10; y < GRID_SIZE - 1; y++) {
                buffer << "    ┃";
                for (int x = 0; x < GRID_SIZE; x++) buffer << cellSymbol(x, y);
                buffer << "┃    ┃";

                if (y == 10) buffer << " ❌ Q - Quit                   ┃\n";
                else if (y == 11) buffer << " 🔄 R - Restart                ┃\n";
                else buffer << "                               ┃\n";
            }

            // Last row
            buffer << "    ┃";
            for (int x = 0; x < GRID_SIZE; x++) buffer << cellSymbol(x, GRID_SIZE - 1);
            buffer << "┃    ┗━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━┛\n";

            buffer << "    ┗";
            for (int i = 0; i < GRID_SIZE * 2; i++) buffer << "━";
            buffer << "┛\n";
        }
        
        // Single write operation
        cout << buffer.str();
        cout.flush();
    }
    
    bool isGameOver() const { return gameOver; }
    
    void reset() {
        spawnPlayers();
        food = Food();
        gameOver = false;
        firstRender = true;
        ensureFoodNotOnSnake();
    }
};

int main() {
    srand(time(0));
    setupConsole();
    
    GameBoard game;
    char input;
    
    while (true) {
        game.render();
        
        if (game.isGameOver()) {
            while (true) {
                if (kbhit()) {
                    input = getArrowKey();
                    if (input == 'r' || input == 'R') {
                        game.reset();
                        break;
                    } else if (input == 'q' || input == 'Q') {
                        cleanupConsole();
                        cout << "\n  Thanks for playing! 👋\n\n";
                        return 0;
                    }
                }
                sleepMs(10);
            }
        } else {
            while (kbhit()) {
                input = getArrowKey();
                if (input == 'q' || input == 'Q') {
                    cleanupConsole();
                    cout << "\n  Thanks for playing! 👋\n\n";
                    return 0;
                }
                game.handleInput(input);
            }

            game.update();
            sleepMs(250);
        }
    }
    
    return 0;
}