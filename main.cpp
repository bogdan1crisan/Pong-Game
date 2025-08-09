#include <iostream>
#include <raylib.h>

using namespace std;

const int swidth = 1000;
const int sheight = 600;
const int Win=5;

Color  CoralPink={242, 94, 94, 255};
Color  Purple={67, 35, 83, 255};
Color  Magenta={104, 35, 69, 255};

int playerScore = 0;
int enemyScore = 0;

class Ball
{
    public:
    float x,y;
    int speedx,speedy;
    int radius;
    void Draw()
    {
        DrawCircle(x, y, radius, CoralPink);
    }
    void Move()
    {
        x += speedx;
        y += speedy;
        if (y < radius || y > GetScreenHeight() - radius) 
        {
            speedy *= -1; // Bounce off top and bottom walls
        }
        if (x < radius)
        {
            playerScore++;
            Reset();
        } 
        if(x > GetScreenWidth() - radius) 
        {
            enemyScore++;
            Reset();
        }
    }
    void Reset()
    {
        x = GetScreenWidth() / 2;
        y = GetScreenHeight() / 2;
        int speedChoices[2]={-1,1};
        speedx*=speedChoices[GetRandomValue(0, 1)];
        speedy*=speedChoices[GetRandomValue(0, 1)];
    }

} ball;

class Paddle
{
    protected:
    void LimitMovement()
    {
        if(y < 0) y = 0;
        if(y > GetScreenHeight()-height) y =  GetScreenHeight()-height;
    }

    public:
    float x, y;
    float width, height;
    int speed;
    virtual void Move1() {} // Virtual function to be overridden by derived classes
    virtual ~Paddle() {} // Virtual destructor for proper cleanup in derived classes
    void Draw()
    {
        DrawRectangleRounded(Rectangle{x, y, width, height}, 0.8, 0, CoralPink);
    }
    void Move()
    {
        if(IsKeyDown(KEY_UP))
        {
            y -= speed; // Move up
        }
        if(IsKeyDown(KEY_DOWN))
        {
            y += speed; // Move down
        }
        LimitMovement();
    }
} player;

class EnemyPlayer : public Paddle
{
    public:
    void Move1()
    {
        if(IsKeyDown(KEY_W))
        {
            y -= speed; // Move up
        }
        if(IsKeyDown(KEY_S))
        {
            y += speed; // Move down
        }
        LimitMovement();
    }
};

class EnemyPaddle : public Paddle
{
    public:
    void Move1()
    {
        if(y + height/2 > ball.y)
        {
            y-= speed; // Move up
        }
        if(y + height/2 <= ball.y)
        {
            y+= speed; // Move down
        }
        LimitMovement();
    }
};

void ShowEndScreen()
{
    WaitTime(0.3);
    EndDrawing();
    BeginDrawing();
    ClearBackground(Purple);
    if(enemyScore >= Win)
        DrawText("The enemy won.", swidth / 2 - MeasureText("The enemy won.", 80) / 2, sheight / 2 - 40, 80, CoralPink);
    else if(playerScore >= Win)
        DrawText("The player won.", swidth / 2 - MeasureText("The player won.", 80) / 2, sheight / 2 - 40, 80, CoralPink);
    EndDrawing();
    WaitTime(3.0);
}

int main () {
    cout << "Let's play pong!" << endl;
    InitWindow(swidth, sheight, "Pong Game");
    SetTargetFPS(60);

    bool pressed1 = false;
    bool pressed2 = false;
    Rectangle Button1 = {133, sheight/2-75, 300, 150};
    Rectangle Button2 = {swidth - 133 - 300, sheight/2-75, 300, 150};
    while(!pressed1 && !pressed2)
    {
        BeginDrawing();
        //draw ui
        ClearBackground(Purple);
        DrawText(TextFormat("Pong Game"), swidth / 2 - MeasureText("Pong Game", 80) / 2, 60, 80, CoralPink);
        DrawRectangleRec(Button1, CoralPink);
        DrawText(TextFormat("1 Player"), swidth / 2 - 320, sheight / 2 - 25, 55, Purple);
        DrawRectangleRec(Button2, CoralPink);
        DrawText(TextFormat("2 Players"), swidth / 2 + 88, sheight / 2 - 25, 55, Purple);
        DrawText(TextFormat("by Bogdan Crisan"), swidth / 2 - MeasureText("by Bogdan Crisan", 40) / 2, sheight - 100, 40, CoralPink);

        //press buttons
        Vector2 mousePoint = GetMousePosition();
        if(CheckCollisionPointRec(mousePoint, Button1))
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
                pressed1=true;
        }
        if(CheckCollisionPointRec(mousePoint, Button2))
        {
            if (IsMouseButtonDown(MOUSE_BUTTON_LEFT))
                pressed2=true;
        }
        EndDrawing();
    }

    Paddle* enemy = nullptr;

    if(pressed1)
    {
        enemy = new EnemyPaddle();
    }
    else if (pressed2)
    {
        enemy = new EnemyPlayer();
    }
    

    ball.radius = 14;
    ball.x = swidth / 2;
    ball.y = sheight / 2;
    ball.speedx = 6;
    ball.speedy = 6;

    player.width = 20;
    player.height = 100;
    player.x = swidth - player.width - 20;
    player.y = sheight / 2 - player.height / 2;
    player.speed = 5;

    enemy->width = 20;
    enemy->height = 100;
    enemy->x = 20;
    enemy->y = sheight / 2 - enemy->height / 2;
    enemy->speed = 5;

    while(WindowShouldClose() == false) 
    {
        BeginDrawing();

        //move
        ball.Move();
        player.Move();
        enemy->Move1();

        //check collision
        if(CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{enemy->x, enemy->y, enemy->width, enemy->height}))
            ball.speedx *= -1;
        if(CheckCollisionCircleRec(Vector2{ball.x, ball.y}, ball.radius, Rectangle{player.x, player.y, player.width, player.height}))
            ball.speedx *= -1;

        //draw background
        ClearBackground(Magenta);
        DrawRectangle(swidth/2, 0, swidth, sheight, Purple);
        DrawCircle(swidth / 2, sheight / 2, 130, Magenta);
        DrawCircle(swidth / 2, sheight / 2, 120, Purple);
        
        //draw moving parts
        ball.Draw();
        player.Draw();
        enemy->Draw();

        //score text
        DrawText(TextFormat("%i", playerScore), 3*swidth / 4, 20, 40, CoralPink);
        DrawText(TextFormat("%i", enemyScore), swidth / 4, 20, 40, CoralPink);

        //end
        if(enemyScore >= Win || playerScore >= Win)
        {
            ShowEndScreen();
            break;
        }

        EndDrawing();
    }
    delete enemy;
    CloseWindow();
    return 0;
}