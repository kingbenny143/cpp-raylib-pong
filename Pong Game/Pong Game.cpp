// libraries
#include <iostream>
#include <raylib.h>

using namespace std;

// Colors
Color Green = Color{ 45, 185, 54, 225};
Color Dark_Green = Color{ 50, 160, 33, 225 };
Color Light_Green = Color{ 129, 250, 84, 225 };
Color Yellow = Color{ 243, 213, 10, 225};

// Scores
int player_score = 0;
int cpu_score = 0;


class Ball
{
public:
    float x, y;
    int speed_x, speed_y;
    int radius;

    void Draw()
    {
        DrawCircle(x, y, radius, Yellow);
    }

    void Update()
    {
        x += speed_x;
        y += speed_y;

        if (y + radius >= GetScreenHeight() || y - radius <= 0)
        {
            speed_y *= -1;
        }

        if (x + radius >= GetScreenWidth())
        {
            cpu_score++;
            ResetBall();
        }
            
            
        if(x - radius <= 0)
		{
            player_score++;
            ResetBall();
		}


    }

    void ResetBall()
    {
		x = GetScreenWidth() / 2;
        y = GetScreenHeight() / 2;

        int speed_choices[2] = { -1,1 };

        speed_x *= speed_choices[GetRandomValue(0, 1)];
		speed_y *= speed_choices[GetRandomValue(0, 1)];

    }
};

class Paddle
{
protected:
    void LimitMovement()
    {
        if (y <= 0)
        {
            y = 0;
        }

        if (y + height >= GetScreenHeight())
        {
            y = GetScreenHeight() - height;
        }
    }

public:
    float x, y;
    float width, height;
    int speed;

    void Draw()
    {
        DrawRectangleRounded(Rectangle{ x, y, width, height }, 0.8, 0, WHITE);
    }

    void Update()
    {
        if (IsKeyDown(KEY_UP))
        {
            y = y - speed;
        }

        if (IsKeyDown(KEY_DOWN))
        {
            y = y + speed;
        }

        LimitMovement();
    }
};

class CpuPaddle : public Paddle
{
public:
    void Update(int ball_y)
    {
        if (y + height / 2 > ball_y)
        {
            y = y - speed;
        }

        if (y + height / 2 <= ball_y)
        {
            y = y + speed;
        }

        LimitMovement();
    }
};

Ball ball;
Paddle player;
CpuPaddle cpu;

int main()
{
    cout << "Starting the game" << endl;

    const int Screen_width = 1280;
    const int Screen_height = 800;

    InitWindow(Screen_width, Screen_height, "Pong Game");
    SetTargetFPS(60);

	// ball Class Member Initialization
    ball.radius = 20;
    ball.x = Screen_width / 2;
    ball.y = Screen_height / 2;
    ball.speed_x = 7;
    ball.speed_y = 7;

    // player Class Member Initialization
    player.width = 25;
    player.height = 120;
    player.x = Screen_width - player.width - 10;
    player.y = Screen_height / 2 - player.height / 2;
    player.speed = 6;

	// cpu Class Member Initialization
    cpu.height = 100;
    cpu.width = 25;
    cpu.x = 10;
    cpu.y = Screen_height / 2 - cpu.height / 2;
    cpu.speed = 6;

    // Game Loop
    while (WindowShouldClose() == false)
    {
        BeginDrawing();

        ball.Update();
        player.Update();
        cpu.Update(ball.y);

        if (CheckCollisionCircleRec({ ball.x, ball.y }, ball.radius, { player.x, player.y, player.width, player.height })) {
            ball.speed_x *= -1;
        }

        if (CheckCollisionCircleRec({ ball.x, ball.y }, ball.radius, { cpu.x, cpu.y, cpu.width, cpu.height })) {
            ball.speed_x *= -1;
        }

        ClearBackground(Dark_Green);

        DrawRectangle(Screen_width / 2, 0, Screen_width / 2, Screen_height, Green);
		DrawCircle(Screen_width / 2, Screen_height / 2, 150, Light_Green);


        DrawLine(Screen_width / 2, 0, Screen_width / 2, Screen_height, WHITE);

        ball.Draw();
        cpu.Draw();
        player.Draw();

        DrawText(TextFormat("%i", cpu_score), Screen_width / 4 - 20, 20, 80, WHITE);
        DrawText(TextFormat("%i", player_score), 3 * Screen_width / 4 - 20, 20, 80, WHITE);
        
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
