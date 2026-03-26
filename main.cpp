// ############
// # INCLUDES #
// ############

#include <cmath>
#include <vector>
#include "raylib.h"

// #############
// # CONSTANTS #
// #############

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

// ########
// # WALL #
// ########

class Wall {
public:
    
    Rectangle rectangle;
    Color color;

    
    Wall(float x, float y, float width, float height, Color color) {
        this->rectangle = {x, y, width, height};
        this->color = color;
    }

    void draw() {
        DrawRectangleRec(this->rectangle, this->color);
    }
};

// #########
// # FLOOR #
// #########

class Floor {
public:

    Rectangle rectangle;
    Color color;

    Floor(float x, float y, float width, float height, Color color) {
        this->rectangle = {x, y, width, height};
        this->color = color;
    }

    void draw() {
        DrawRectangleRec(this->rectangle, this->color);
    }
};

// ########
// # BALL #
// ########

class Ball {
public:

    int x; int y; float radius;
    float velocity_y; float velocity_x;
    Color color;
    float speed;

    Ball(int x, int y, float radius, Color color, float speed) {
        this->x = x;
        this->y = y;
        this->radius = radius*20;
        this->color = color;
        this->velocity_y = 2.0;
        this->velocity_x = 5.0;
        this->speed = speed;
    }

    void draw() {
        DrawCircle(this->x, this->y, this->radius, this->color);
    }

    void update(std::vector<Floor> floors, std::vector<Wall> walls) {
        this->velocity_y += this->speed;
        this->x += this->velocity_x;
        this->y += this->velocity_y; 

        // #####################
        // # GLOBAL COLLISIONS #
        // #####################

        if (this->x + this->radius >= GetScreenWidth()) {
            this->x = GetScreenWidth() - this->radius;
            this->velocity_x *= -0.8;
        } 
        if (this->x - this->radius <= 0) {
            this->x = this->radius;
            this->velocity_x *= -0.8;
        }
        if (this->y + this->radius >= GetScreenHeight()) {
            this->y = GetScreenHeight() - this->radius;
            this->velocity_y *= -0.8;
        }
        if (this->y - this->radius <= 0) {
            this->y = this->radius;
            this->velocity_y *= -0.8;
        }

        // ##########################
        // # LOCAL FLOOR COLLISIONS #
        // ##########################

        for (int i = 0; i < floors.size(); i++) {
            bool within_x = this->x >= floors[i].rectangle.x && this->x <= (floors[i].rectangle.x + floors[i].rectangle.width);
            if (within_x) {
                if (this->y + this->radius >= floors[i].rectangle.y && this->y - this->radius < floors[i].rectangle.y) {
                    this->y = floors[i].rectangle.y - this->radius;
                    this->velocity_y *= -0.8;
                }
            }
        }                                                            

        // #########################
        // # LOCAL WALL COLLISIONS #
        // #########################

        for (int i = 0; i < walls.size(); i++) {
            bool within_y = this->y > walls[i].rectangle.y && this->y < (walls[i].rectangle.y + walls[i].rectangle.height);
            if (within_y) {
                if (this->velocity_x > 0 && (this->x + this->radius >= walls[i].rectangle.x && this->x < walls[i].rectangle.x)) {
                    this->x = walls[i].rectangle.x - this->radius;
                    this->velocity_x *= -0.8;
                }

                if (this->velocity_x < 0 && (this->x - this->radius <= (walls[i].rectangle.x + walls[i].rectangle.width) && this->x > walls[i].rectangle.x + walls[i].rectangle.width)) {
                    this->x = (walls[i].rectangle.x + walls[i].rectangle.width) + this->radius;
                    this->velocity_x *= -0.8;
                }
            }
        }
    }
};

int main() {
    
    // ###################
    // # INITIALIZATIONS #
    // ###################

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Physics engine in cpp");
    SetTargetFPS(60);

    Ball ball1 = Ball(400, 20, 1, DARKBLUE, 0.98);
    Ball ball2 = Ball(200, 50, 1, DARKBROWN, 0.98);
    Ball ball3 = Ball(600, 100, 1, DARKGREEN, 0.98);

    Floor floor = Floor(20, 500, 760, 20, BLACK);

    Wall wall = Wall(540, 0, 10, 500, BLACK);

    std::vector<Ball> balls = {ball1, ball2, ball3};
    std::vector<Floor> floors = {floor};
    std::vector<Wall> walls = {wall};

    // #########
    // # LOGIC #
    // #########
    
    while (!WindowShouldClose()) {
        for (int i = 0; i < balls.size(); i++) {
            balls[i].update(floors, walls);
        }

        for (int i = 0; i < balls.size(); i++) {
            for (int j = i + 1; j < balls.size(); j++) {
                int dxt = balls[j].x - balls[i].x;
                int dyt = balls[j].y - balls[i].y;
                
                double dx = dxt * 1.0;
                double dy = dyt * 1.0;

                double distance = sqrt(pow(dx, 2) + pow(dy, 2));

                if (distance < balls[i].radius + balls[j].radius) {
                    float tmpx = 0;
                    float tmpy = 0;
                    tmpx = balls[i].velocity_x;
                    tmpy = balls[i].velocity_y;
                    balls[i].velocity_x = balls[j].velocity_x;
                    balls[i].velocity_y = balls[j].velocity_y;
                    balls[j].velocity_x = tmpx;
                    balls[j].velocity_y = tmpy;
                }
            }  
        }
        
        BeginDrawing();
        ClearBackground(RAYWHITE);

        floor.draw();
        wall.draw();

        for (int i = 0; i < balls.size(); i++) {
            balls[i].draw();
        }
        
        EndDrawing();
    }

    // ##############
    // # POST LOGIC #
    // ##############

    CloseWindow();
    return 0;
}