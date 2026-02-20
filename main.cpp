#include <iostream>
#define PI 3
#define GRAVITY 9
#define CANVAS_WIDTH 30
#define CANVAS_HEIGHT 30

struct Coordinate
{
    int X;
    int Y;
};

class Direction
{
    int Left = 0;
    int Right = 0;
    int Top = 0;
    int Bottom = 0;
    int Center_X = 0;
    int Center_Y = 0;

public:
    Direction(int A, int B)
    {
        Center_X = A;
        Center_Y = B;
    }

    void Set_Center(int A, int B)
    {
        Center_X = A;
        Center_Y = B;
    }

    Coordinate Calculate()
    {
        Coordinate C;
        C.Y = Center_X + (Right - Left);
        C.X = Center_Y + (Bottom - Top);
        return C;
    }

    void Set_Left(int A) { Left = A; }
    void Set_Right(int B) { Right = B; }
    void Set_Top(int C) { Top = C; }
    void Set_Bottom(int D) { Bottom = D; }
};

class Stack
{
    struct Node
    {
        std::string Name;
        Node *Ptr;
    };

    Node Top_Node;
    int Amount = 1;

public:
    Stack(std::string First_Action)
    {
        Top_Node.Name = First_Action;
        Top_Node.Ptr = nullptr;
    }

    void Push(std::string Action)
    {
        Node *Old_Node = new Node;
        Old_Node->Name = Top_Node.Name;
        Old_Node->Ptr = Top_Node.Ptr;

        Top_Node.Name = Action;
        Top_Node.Ptr = Old_Node;
        Amount++;
    }

    std::string Pop()
    {
        std::string Action = Top_Node.Name;
        if (Amount != 1)
        {
            Node *Temp_Ptr = Top_Node.Ptr;
            Top_Node.Name = Temp_Ptr->Name;
            Top_Node.Ptr = Temp_Ptr->Ptr;
            Amount--;
        }
        return Action;
    }
};

Stack Global_Actions("Canvas");

char Cur_Frame[CANVAS_WIDTH][CANVAS_HEIGHT] = {};

class Frames
{
public:
    Frames()
    {
        for (int I = 0; I < CANVAS_WIDTH; I++)
            for (int J = 0; J < CANVAS_HEIGHT; J++)
                Cur_Frame[I][J] = ' ';
    }

    void Print()
    {
        for (int I = 0; I < CANVAS_WIDTH; I++)
        {
            for (int J = 0; J < CANVAS_HEIGHT; J++)
                std::cout << Cur_Frame[I][J];
            std::cout << "\n";
        }
    }

    void Draw_Wall(int Col)
    {
        if (Col > CANVAS_HEIGHT)
            return;
        for (int I = 0; I < CANVAS_WIDTH; I++)
            Cur_Frame[I][Col] = '#';
    }

    void Draw_Circle(int Center_X, int Center_Y, int Radius)
    {
        for (int Y = Center_Y - Radius; Y <= Center_Y + Radius; Y++)
        {
            for (int X = Center_X - Radius; X <= Center_X + Radius; X++)
            {
                if (X < 0 || X >= CANVAS_WIDTH || Y < 0 || Y >= CANVAS_HEIGHT)
                    continue;
                if ((X - Center_X) * (X - Center_X) + (Y - Center_Y) * (Y - Center_Y) <= (Radius * Radius))
                    Cur_Frame[X][Y] = 'o';
            }
        }
        if (Center_X >= 0 && Center_X < CANVAS_WIDTH && Center_Y >= 0 && Center_Y < CANVAS_HEIGHT)
            Cur_Frame[Center_X][Center_Y] = '#';
    }

    void Clear_Circle(int Center_X, int Center_Y, int Radius)
    {
        for (int Y = Center_Y - Radius; Y <= Center_Y + Radius; Y++)
        {
            for (int X = Center_X - Radius; X <= Center_X + Radius; X++)
            {
                if (X < 0 || X >= CANVAS_WIDTH || Y < 0 || Y >= CANVAS_HEIGHT)
                    continue;
                if ((X - Center_X) * (X - Center_X) + (Y - Center_Y) * (Y - Center_Y) <= (Radius * Radius))
                    Cur_Frame[X][Y] = ' ';
            }
        }
        if (Center_X >= 0 && Center_X < CANVAS_WIDTH && Center_Y >= 0 && Center_Y < CANVAS_HEIGHT)
            Cur_Frame[Center_X][Center_Y] = ' ';
    }
};

Frames Frame;

int main()
{
    Frame.Draw_Wall(1);
    Frame.Draw_Circle(15, 15, 2);
    Frame.Draw_Wall(29);
    Frame.Print();
    Frame.Clear_Circle(15, 15, 2);
    std::cout << "------------------------------\n";
    Direction Ball(15, 15);
    Ball.Set_Left(10);
    Ball.Set_Right(4);
    std::cout << "X: " << Ball.Calculate().X << " Y: " << Ball.Calculate().Y << "\n";
    Frame.Draw_Circle(Ball.Calculate().X, Ball.Calculate().Y, 2);
    Frame.Print();
    return 0;
}