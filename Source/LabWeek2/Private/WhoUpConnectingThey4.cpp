// Fill out your copyright notice in the Description page of Project Settings.


#include "WhoUpConnectingThey4.h"

void AWhoUpConnectingThey4::Hey()
{
	GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("hey....."));

	
}

// Sets default values
AWhoUpConnectingThey4::AWhoUpConnectingThey4()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

// Called when the game starts or when spawned
void AWhoUpConnectingThey4::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AWhoUpConnectingThey4::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

struct pos
{
    int x;
    int y;
};

TArray<TArray<int>> board2d =
{
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0, 0, 0, 0, 0}
};

int player = 1;

void DrawLine(int row)
{
    GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("|"));
    for (int slot : board2d[row])
    {
        switch (slot)
        {
            case 0:
            {
                GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("-"));
                break;
            }
            case 1:
            {
                GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("X"));
                break;
            }
            case 2:
            {
                GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("O"));
                break;
            }
        }
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("|"));
    }
    GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("\n"));
}

void DrawNumbers()
{
    GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("|"));
    for (int i = 0; i < board2d.Num() + 1; i++)
    {
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, FString::FromInt(i));
        GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("|"));
    }
    GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("\n"));
}

void DrawBoard()
{
    DrawNumbers();
    for (int i = 0; i < board2d.Num(); i++)
    {
        DrawLine(i);
    }
    DrawNumbers();
}

pos PlaceChip(int row)
{
    for (int i = board2d.Num() - 1; i >= 0; i--)
    {
        if (board2d[i][row] == 0)
        {
            board2d[i][row] = player;
            return pos{ row, i };
            break;
        }
    }
    return pos{ -1,-1 };
}

void SwapPlayer()
{
    if (player == 1) player = 2;
    else player = 1;
}

int Flip(int in)
{
    if (in == 1) return 2;
    if (in == 2) return 1;
}

bool CheckDraw()
{
    for (int i = 0; i < board2d.Num() + 1; i++)
    {
        if (board2d[0][i] == 0) return false;
    }
    return true;
}

// true == win
bool CheckWin(pos lastChip)
{
 /*   int chipType = board2d[lastChip.y][lastChip.x];

    for (size_t i = 0; i < 4; i++)
    {
        if (board2d[lastChip.y - i][lastChip.x] != chipType) return false;
    }
    return true;*/

    return false;
}

// true == win
bool CheckBoard(pos lastChip)
{
    if (CheckDraw()) return true;
    if (CheckWin(lastChip)) return true;

    return false;
}

pos DoTurn()
{
    int input = -1;
    GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("\n\n\n"));
    std::cin >> input;
    pos lastChip = PlaceChip(input);
    SwapPlayer();
    return lastChip;
}

void GameLoop()
{
    pos lastChip;
    do
    {
        DrawBoard();
        lastChip = DoTurn();
    } while (CheckBoard(lastChip) == false);
}

int main()
{
    GameLoop();

    //game end

    DrawBoard();
    GEngine->AddOnScreenDebugMessage(-1, 5.f, FColor::Red, TEXT("\n\n\n   !!!!!!!!\n game over!!!\n   !!!!!!!!\n\n\n "));
}