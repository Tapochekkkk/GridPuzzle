// ColorSlidingPuzzle.cpp
#include "ColorSlidingPuzzle.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"

AColorSlidingPuzzle::AColorSlidingPuzzle()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AColorSlidingPuzzle::BeginPlay()
{
    Super::BeginPlay();
    InitializeBoard(Rows, Cols);
}

void AColorSlidingPuzzle::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void AColorSlidingPuzzle::InitializeBoard(int32 InRows, int32 InCols)
{
    Rows = FMath::Clamp(InRows, 3, 10);
    Cols = FMath::Clamp(InCols, 3, 10);

    Board.SetNum(Rows);
    IsMovable.SetNum(Rows);
    
    for (int32 i = 0; i < Rows; i++)
    {
        Board[i].SetNum(Cols);
        IsMovable[i].SetNum(Cols);
        
        for (int32 j = 0; j < Cols; j++)
        {
            Board[i][j] = EBlockColor::Empty;
            IsMovable[i][j] = true;
        }
    }

    for (int32 i = 0; i < Rows; i++)
    {
        if (i < Rows - 1)
        {
            Board[i][0] = EBlockColor::Blue;
            IsMovable[i][0] = true;
        }
    }

    for (int32 i = 0; i < Rows; i++)
    {
        if (i < Rows - 1)
        {
            Board[i][1] = EBlockColor::Green;
            IsMovable[i][1] = true;
        }
    }

    for (int32 i = 0; i < Rows; i++)
    {
        if (i < Rows - 1)
        {
            Board[i][2] = EBlockColor::Red;
            IsMovable[i][2] = true;
        }
    }

    for (int32 i = 0; i < Rows; i++)
    {
        for (int32 j = 3; j < Cols; j++)
        {
            if ((i + j) % 3 == 0 && i > 0 && i < Rows - 1)
            {
                Board[i][j] = EBlockColor::Black;
                IsMovable[i][j] = false;
            }
        }
    }

    Board[Rows - 1][Cols - 1] = EBlockColor::Empty;
    IsMovable[Rows - 1][Cols - 1] = true;
    EmptyPosition = FVector2D(Rows - 1, Cols - 1);

    ShuffleBoard(200);
}

bool AColorSlidingPuzzle::TryMoveBlock(int32 Row, int32 Col)
{
    if (!IsValidPosition(Row, Col))
        return false;
    
    if (!IsMovable[Row][Col])
        return false;
    
    if (Board[Row][Col] == EBlockColor::Empty || Board[Row][Col] == EBlockColor::Black)
        return false;
    
    if (!IsAdjacentToEmpty(Row, Col))
        return false;

    int32 EmptyRow = FMath::RoundToInt(EmptyPosition.X);
    int32 EmptyCol = FMath::RoundToInt(EmptyPosition.Y);

    SwapBlocks(Row, Col, EmptyRow, EmptyCol);
    EmptyPosition = FVector2D(Row, Col);
    
    OnBlockMoved.Broadcast();

    if (CheckVictory())
    {
        OnVictory.Broadcast();
        UE_LOG(LogTemp, Warning, TEXT("Победа! Все цвета на своих местах!"));
    }
    
    return true;
}

bool AColorSlidingPuzzle::CheckVictory() const
{
    for (int32 i = BlueZoneStartRow; i <= BlueZoneEndRow; i++)
    {
        for (int32 j = 0; j < Cols; j++)
        {
            if (Board[i][j] != EBlockColor::Blue && Board[i][j] != EBlockColor::Empty)
                return false;
        }
    }

    for (int32 i = GreenZoneStartRow; i <= GreenZoneEndRow; i++)
    {
        for (int32 j = 0; j < Cols; j++)
        {
            if (Board[i][j] != EBlockColor::Green && Board[i][j] != EBlockColor::Empty)
                return false;
        }
    }

    for (int32 i = RedZoneStartRow; i <= RedZoneEndRow; i++)
    {
        for (int32 j = 0; j < Cols; j++)
        {
            if (Board[i][j] != EBlockColor::Red && Board[i][j] != EBlockColor::Empty)
                return false;
        }
    }

    int32 BlueCount = 0, GreenCount = 0, RedCount = 0;
    int32 TotalBlue = 0, TotalGreen = 0, TotalRed = 0;
    
    for (int32 i = 0; i < Rows; i++)
    {
        for (int32 j = 0; j < Cols; j++)
        {
            if (Board[i][j] == EBlockColor::Blue)
            {
                TotalBlue++;
                if (IsInZone(i, EBlockColor::Blue))
                    BlueCount++;
            }
            else if (Board[i][j] == EBlockColor::Green)
            {
                TotalGreen++;
                if (IsInZone(i, EBlockColor::Green))
                    GreenCount++;
            }
            else if (Board[i][j] == EBlockColor::Red)
            {
                TotalRed++;
                if (IsInZone(i, EBlockColor::Red))
                    RedCount++;
            }
        }
    }
    
    return (BlueCount == TotalBlue && GreenCount == TotalGreen && RedCount == TotalRed);
}

FBlockData AColorSlidingPuzzle::GetBlockData(int32 Row, int32 Col) const
{
    FBlockData Data;
    Data.Row = Row;
    Data.Col = Col;
    
    if (IsValidPosition(Row, Col))
    {
        Data.Color = Board[Row][Col];
        Data.bIsMovable = IsMovable[Row][Col];
    }
    
    return Data;
}

void AColorSlidingPuzzle::GetBoardSize(int32& OutRows, int32& OutCols) const
{
    OutRows = Rows;
    OutCols = Cols;
}

void AColorSlidingPuzzle::ResetGame()
{
    InitializeBoard(Rows, Cols);
}

FVector2D AColorSlidingPuzzle::GetEmptyCellPosition() const
{
    return EmptyPosition;
}

bool AColorSlidingPuzzle::IsValidPosition(int32 Row, int32 Col) const
{
    return Row >= 0 && Row < Rows && Col >= 0 && Col < Cols;
}

bool AColorSlidingPuzzle::IsInZone(int32 Row, EBlockColor Color) const
{
    switch (Color)
    {
        case EBlockColor::Blue:
            return Row >= BlueZoneStartRow && Row <= BlueZoneEndRow;
        case EBlockColor::Green:
            return Row >= GreenZoneStartRow && Row <= GreenZoneEndRow;
        case EBlockColor::Red:
            return Row >= RedZoneStartRow && Row <= RedZoneEndRow;
        default:
            return false;
    }
}

void AColorSlidingPuzzle::FindEmptyCell()
{
    for (int32 i = 0; i < Rows; i++)
    {
        for (int32 j = 0; j < Cols; j++)
        {
            if (Board[i][j] == EBlockColor::Empty)
            {
                EmptyPosition = FVector2D(i, j);
                return;
            }
        }
    }
}

void AColorSlidingPuzzle::ShuffleBoard(int32 Moves)
{
    for (int32 Move = 0; Move < Moves; Move++)
    {
        TArray<FVector2D> ValidMoves;
        int32 EmptyRow = FMath::RoundToInt(EmptyPosition.X);
        int32 EmptyCol = FMath::RoundToInt(EmptyPosition.Y);

        TArray<FVector2D> Directions = {
            FVector2D(-1, 0), FVector2D(1, 0),
            FVector2D(0, -1), FVector2D(0, 1)
        };
        
        for (const FVector2D& Dir : Directions)
        {
            int32 NewRow = EmptyRow + FMath::RoundToInt(Dir.X);
            int32 NewCol = EmptyCol + FMath::RoundToInt(Dir.Y);
            
            if (IsValidPosition(NewRow, NewCol) && IsMovable[NewRow][NewCol])
            {
                ValidMoves.Add(FVector2D(NewRow, NewCol));
            }
        }
        
        if (ValidMoves.Num() > 0)
        {
            int32 Index = FMath::RandRange(0, ValidMoves.Num() - 1);
            int32 MoveRow = FMath::RoundToInt(ValidMoves[Index].X);
            int32 MoveCol = FMath::RoundToInt(ValidMoves[Index].Y);
            
            SwapBlocks(EmptyRow, EmptyCol, MoveRow, MoveCol);
            EmptyPosition = FVector2D(MoveRow, MoveCol);
        }
    }

    if (!HasValidMoves())
    {
        ShuffleBoard(Moves * 2);
    }
}

bool AColorSlidingPuzzle::HasValidMoves() const
{
    int32 EmptyRow = FMath::RoundToInt(EmptyPosition.X);
    int32 EmptyCol = FMath::RoundToInt(EmptyPosition.Y);
    
    TArray<FVector2D> Directions = {
        FVector2D(-1, 0), FVector2D(1, 0),
        FVector2D(0, -1), FVector2D(0, 1)
    };
    
    for (const FVector2D& Dir : Directions)
    {
        int32 NewRow = EmptyRow + FMath::RoundToInt(Dir.X);
        int32 NewCol = EmptyCol + FMath::RoundToInt(Dir.Y);
        
        if (IsValidPosition(NewRow, NewCol) && IsMovable[NewRow][NewCol])
        {
            return true;
        }
    }
    
    return false;
}

TArray<FVector2D> AColorSlidingPuzzle::GetValidMoves(int32 Row, int32 Col) const
{
    TArray<FVector2D> Moves;
    
    if (!IsValidPosition(Row, Col) || !IsMovable[Row][Col])
        return Moves;
    
    TArray<FVector2D> Directions = {
        FVector2D(-1, 0), FVector2D(1, 0),
        FVector2D(0, -1), FVector2D(0, 1)
    };
    
    for (const FVector2D& Dir : Directions)
    {
        int32 NewRow = Row + FMath::RoundToInt(Dir.X);
        int32 NewCol = Col + FMath::RoundToInt(Dir.Y);
        
        if (IsValidPosition(NewRow, NewCol) && Board[NewRow][NewCol] == EBlockColor::Empty)
        {
            Moves.Add(FVector2D(NewRow, NewCol));
        }
    }
    
    return Moves;
}

bool AColorSlidingPuzzle::IsAdjacentToEmpty(int32 Row, int32 Col) const
{
    int32 EmptyRow = FMath::RoundToInt(EmptyPosition.X);
    int32 EmptyCol = FMath::RoundToInt(EmptyPosition.Y);
    
    return (FMath::Abs(Row - EmptyRow) + FMath::Abs(Col - EmptyCol)) == 1;
}

void AColorSlidingPuzzle::SwapBlocks(int32 Row1, int32 Col1, int32 Row2, int32 Col2)
{
    if (!IsValidPosition(Row1, Col1) || !IsValidPosition(Row2, Col2))
        return;
    
    EBlockColor TempColor = Board[Row1][Col1];
    Board[Row1][Col1] = Board[Row2][Col2];
    Board[Row2][Col2] = TempColor;
    
    bool TempMovable = IsMovable[Row1][Col1];
    IsMovable[Row1][Col1] = IsMovable[Row2][Col2];
    IsMovable[Row2][Col2] = TempMovable;
}

void AColorSlidingPuzzle::PrintBoard() const
{
    FString BoardString = TEXT("\n=== Игровое поле ===\n");
    
    for (int32 i = 0; i < Rows; i++)
    {
        for (int32 j = 0; j < Cols; j++)
        {
            FString ColorChar;
            switch (Board[i][j])
            {
                case EBlockColor::Empty: ColorChar = TEXT("_"); break;
                case EBlockColor::Blue: ColorChar = TEXT("B"); break;
                case EBlockColor::Green: ColorChar = TEXT("G"); break;
                case EBlockColor::Red: ColorChar = TEXT("R"); break;
                case EBlockColor::Black: ColorChar = TEXT("#"); break;
                default: ColorChar = TEXT("?"); break;
            }
            BoardString += ColorChar + TEXT(" ");
        }
        BoardString += TEXT("\n");
    }
    
    BoardString += TEXT("=== Конец поля ===\n");
    UE_LOG(LogTemp, Warning, TEXT("%s"), *BoardString);
}