// ColorSlidingPuzzle.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ColorSlidingPuzzle.generated.h"

UENUM(BlueprintType)
enum class EBlockColor : uint8
{
    Empty,
    Blue,
    Green,
    Red,
    Black
};

USTRUCT(BlueprintType)
struct FBlockData
{
    GENERATED_BODY()
    
    UPROPERTY(BlueprintReadWrite)
    EBlockColor Color = EBlockColor::Empty;
    
    UPROPERTY(BlueprintReadWrite)
    bool bIsMovable = true;
    
    UPROPERTY(BlueprintReadWrite)
    int32 Row = 0;
    
    UPROPERTY(BlueprintReadWrite)
    int32 Col = 0;
};

UCLASS()
class YOURGAME_API AColorSlidingPuzzle : public AActor
{
    GENERATED_BODY()
    
public:
    AColorSlidingPuzzle();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable, Category = "Puzzle")
    void InitializeBoard(int32 InRows = 6, int32 InCols = 6);

    UFUNCTION(BlueprintCallable, Category = "Puzzle")
    bool TryMoveBlock(int32 Row, int32 Col);

    UFUNCTION(BlueprintCallable, Category = "Puzzle")
    bool CheckVictory() const;

    UFUNCTION(BlueprintCallable, Category = "Puzzle")
    FBlockData GetBlockData(int32 Row, int32 Col) const;

    UFUNCTION(BlueprintCallable, Category = "Puzzle")
    void GetBoardSize(int32& OutRows, int32& OutCols) const;

    UFUNCTION(BlueprintCallable, Category = "Puzzle")
    void ResetGame();

    UFUNCTION(BlueprintCallable, Category = "Puzzle")
    FVector2D GetEmptyCellPosition() const;

    UPROPERTY(BlueprintAssignable, Category = "Puzzle")
    FSimpleMulticastDelegate OnVictory;

    UPROPERTY(BlueprintAssignable, Category = "Puzzle")
    FSimpleMulticastDelegate OnBlockMoved;

private:
    TArray<TArray<EBlockColor>> Board;
    TArray<TArray<bool>> IsMovable;

    UPROPERTY()
    int32 Rows = 6;
    
    UPROPERTY()
    int32 Cols = 6;

    FVector2D EmptyPosition;

    UPROPERTY(EditAnywhere, Category = "Puzzle")
    int32 BlueZoneStartRow = 0;
    
    UPROPERTY(EditAnywhere, Category = "Puzzle")
    int32 BlueZoneEndRow = 1;
    
    UPROPERTY(EditAnywhere, Category = "Puzzle")
    int32 GreenZoneStartRow = 2;
    
    UPROPERTY(EditAnywhere, Category = "Puzzle")
    int32 GreenZoneEndRow = 3;
    
    UPROPERTY(EditAnywhere, Category = "Puzzle")
    int32 RedZoneStartRow = 4;
    
    UPROPERTY(EditAnywhere, Category = "Puzzle")
    int32 RedZoneEndRow = 5;

    bool IsValidPosition(int32 Row, int32 Col) const;
    bool IsInZone(int32 Row, EBlockColor Color) const;
    void FindEmptyCell();
    void ShuffleBoard(int32 Moves = 100);
    bool HasValidMoves() const;
    TArray<FVector2D> GetValidMoves(int32 Row, int32 Col) const;
    bool IsAdjacentToEmpty(int32 Row, int32 Col) const;
    void SwapBlocks(int32 Row1, int32 Col1, int32 Row2, int32 Col2);

    UFUNCTION(BlueprintCallable, Category = "Puzzle")
    void PrintBoard() const;
};