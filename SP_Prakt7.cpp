#include <iostream>
#include <conio.h>
#include <windows.h>

using namespace std;

const int WIDTH = 10;
const int HEIGHT = 10;
const int DELAY_MS = 100;
const int DELAY_CHUNK_SIZE = 10;

enum Direction { STOP = 0, LEFT, RIGHT, UP, DOWN };

struct PositionNode {
    int x, y;
    PositionNode* next;
    PositionNode(int x = 0, int y = 0) : x(x), y(y), next(nullptr) {}
};

class Snake {
private:
    PositionNode* head;
    PositionNode* tail;
    Direction dir;
    int length;

public:
    Snake(int start_x, int start_y) : dir(STOP), length(1) {
        head = tail = new PositionNode(start_x, start_y);
    }

    ~Snake() {
        PositionNode* current = head;
        while (current != nullptr) {
            PositionNode* next = current->next;
            delete current;
            current = next;
        }
    }

    Direction getDirection() const {
        return dir;
    }

    void setDirection(Direction new_dir) {
        // Запрет движения в противоположном направлении
        if ((dir == LEFT && new_dir != RIGHT) ||
            (dir == RIGHT && new_dir != LEFT) ||
            (dir == UP && new_dir != DOWN) ||
            (dir == DOWN && new_dir != UP) ||
            dir == STOP) {
            dir = new_dir;
        }
    }

    PositionNode* getHead() const {
        return head;
    }

    PositionNode* getTail() const {
        return tail;
    }

    int getLength() const {
        return length;
    }

    bool move(int food_x, int food_y) {
        int new_x = head->x;
        int new_y = head->y;

        switch (dir) {
        case LEFT:
            new_x--;
            break;
        case RIGHT:
            new_x++;
            break;
        case UP:
            new_y--;
            break;
        case DOWN:
            new_y++;
            break;
        case STOP:
            return true;
        }

        bool should_grow = new_x == food_x && new_y == food_y;

        if (checkCollision(new_x, new_y, should_grow))
        {
            return false;
        }
        
        advanceBody(new_x, new_y, should_grow);

        return true;
    }

    bool checkCollision(int new_x, int new_y, bool should_grow) const {
        if (new_x < 0 || new_x >= WIDTH || new_y < 0 || new_y >= HEIGHT) {
            return true;
        }

        // Contains полагает, что на следующий ход хвост змейки останется на своём месте, что правда только если змейка должна вырасти на этом ходе.
        if (!should_grow && tail->x == new_x && tail->y == new_y) {
            return false;
        }
        else {
            return Contains(new_x, new_y);
        }
    }

    void advanceBody(int new_x, int new_y, bool freeze_tail) {
        PositionNode* new_head = new PositionNode(new_x, new_y);
        new_head->next = head;
        head = new_head;

        // Если съели еду - не удаляем хвост
        if (freeze_tail)
        {
            length++;
        }
        else {
            PositionNode* current = head;
            while (current->next->next != nullptr)
                current = current->next;
            delete current->next;
            current->next = nullptr;
            tail = current;
        }
    }

    bool Contains(int x, int y) const {
        PositionNode* current = head;
        while (current != nullptr) {
            if (current->x == x && current->y == y)
                return true;
            current = current->next;
        }
        return false;
    }
};

class Game {
private:
    Snake snake;
    int food_x, food_y;
    bool game_over;
    int width, height, delay, delay_chunk_size;
public:
    Game(int game_width, int game_height, int delay_ms, int delay_chunk_size_ms) : width(game_width), height(game_height), snake(game_width / 2, game_height / 2),
            delay(delay_ms), delay_chunk_size(delay_chunk_size_ms), game_over(false) {
        setlocale(LC_ALL, "RU-ru");
        srand(time(0));
        placeFood();
    }

    void placeFood() {
        do {
            food_x = rand() % width;
            food_y = rand() % height;
        } while (snake.Contains(food_x, food_y) && snake.getLength() < width * height);
    }

    void draw() {
        system("cls");

        // Верхняя стена
        for (int i = 0; i < width + 2; i++)
            cout << "#";
        cout << endl;

        for (int y = 0; y < height; y++) {
            cout << "#"; // Левая стена

            for (int x = 0; x < width; x++) {
                if (x == snake.getHead()->x && y == snake.getHead()->y)
                    cout << "O"; // Голова
                else if (snake.Contains(x, y))
                    cout << "o"; // Тело
                else if (x == food_x && y == food_y)
                    cout << "F"; // Еда
                else
                    cout << " "; // Пусто
            }
            cout << "#" << endl; // Правая стена
        }

        // Нижняя стена
        for (int i = 0; i < width + 2; i++)
            cout << "#";
        cout << endl;

        cout << "Длина: " << snake.getLength() << endl;
        cout << "Управление: WASD или стрелочки. 'X' для выхода." << endl;
    }

    void updateInputDirection(Direction &current) {
        if (_kbhit()) {
            switch (_getch()) {
            case 'a': case 'A': case 75:
                current = LEFT;
                break;
            case 'd': case 'D': case 77:
                current = RIGHT;
                break;
            case 'w': case 'W': case 72:
                current = UP;
                break;
            case 's': case 'S': case 80:
                current = DOWN;
                break;
            case 'x': case 'X':
                game_over = true;
                return;
            }
        }
    }

    void update() {
        if (!snake.move(food_x, food_y)) {
            game_over = true;
            return;
        }

        if (snake.getHead()->x == food_x && snake.getHead()->y == food_y) {
            placeFood();
        }
    }

    void run() {
        while (!game_over) {
            draw();

            Direction current_dir = snake.getDirection();
            for (int i = 0; i < delay / delay_chunk_size; i++)
            {
                Sleep(delay_chunk_size);
                updateInputDirection(current_dir);
            }
            snake.setDirection(current_dir);

            update();
        }
        cout << "Конец игры!" << endl;
    }
};

int main() {
    Game game(WIDTH, HEIGHT, DELAY_MS, DELAY_CHUNK_SIZE);
    game.run();
    return 0;
}