// PuzzleGameMode.cpp
#include "PuzzleGameMode.h"
#include "PuzzleBlock.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"

APuzzleGameMode::APuzzleGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
}

void APuzzleGameMode::BeginPlay()
{
    Super::BeginPlay();
  
    if (!PuzzleBoard)
    {
        TArray<AActor*> FoundActors;
        UGameplayStatics::GetAllActorsOfClass(GetWorld(), AColorSlidingPuzzle::StaticClass(), FoundActors);
        if (FoundActors.Num() > 0)
        {
            PuzzleBoard = Cast<AColorSlidingPuzzle>(FoundActors[0]);
        }
    }
    
    if (PuzzleBoard)
    {

        PuzzleBoard->OnVictory.AddDynamic(this, &APuzzleGameMode::HandleVictory);
        PuzzleBoard->OnBlockMoved.AddDynamic(this, &APuzzleGameMode::HandleBlockMoved);
        
        CreatePuzzleBoard();
    }
}

void APuzzleGameMode::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    ClearDelegates();
    Super::EndPlay(EndPlayReason);
}

void APuzzleGameMode::ClearDelegates()
{
    if (PuzzleBoard)
    {
        PuzzleBoard->OnVictory.RemoveDynamic(this, &APuzzleGameMode::HandleVictory);
        PuzzleBoard->OnBlockMoved.RemoveDynamic(this, &APuzzleGameMode::HandleBlockMoved);
    }
}

void APuzzleGameMode::HandleVictory()
{
    OnPuzzleVictory();

    UE_LOG(LogTemp, Warning, TEXT("Победа! Игра завершена!"));
}

void APuzzleGameMode::HandleBlockMoved()
{
    UpdateUI();

    UE_LOG(LogTemp, Verbose, TEXT("Блок перемещён"));
}

void APuzzleGameMode::CreatePuzzleBoard()
{
    for (APuzzleBlock* Block : PuzzleBlocks)
    {
        if (Block)
            Block->Destroy();
    }
    PuzzleBlocks.Empty();
    
    if (!PuzzleBoard)
        return;
    
    int32 Rows, Cols;
    PuzzleBoard->GetBoardSize(Rows, Cols);

    for (int32 i = 0; i < Rows; i++)
    {
        for (int32 j = 0; j < Cols; j++)
        {
            FBlockData Data = PuzzleBoard->GetBlockData(i, j);
            APuzzleBlock* Block = CreateBlock(i, j, Data.Color, Data.bIsMovable);
            if (Block)
            {
                PuzzleBlocks.Add(Block);
            }
        }
    }
}

APuzzleBlock* APuzzleGameMode::CreateBlock(int32 Row, int32 Col, EBlockColor Color, bool bIsMovable)
{
    return nullptr;
}

void APuzzleGameMode::RefreshAllBlocks()
{
    if (!PuzzleBoard)
        return;
    
    int32 Rows, Cols;
    PuzzleBoard->GetBoardSize(Rows, Cols);
    
    for (int32 i = 0; i < Rows; i++)
    {
        for (int32 j = 0; j < Cols; j++)
        {
            
        }
    }
}