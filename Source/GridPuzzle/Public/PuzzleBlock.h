// PuzzleBlock.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ColorSlidingPuzzle.h"
#include "PuzzleBlock.generated.h"

UCLASS()
class YOURGAME_API APuzzleBlock : public AActor
{
	GENERATED_BODY()
    
public:
	APuzzleBlock();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	void InitializeBlock(int32 InRow, int32 InCol, EBlockColor InColor, bool bInIsMovable);

	UFUNCTION(BlueprintImplementableEvent, Category = "Puzzle")
	void UpdateVisuals();

	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	void GetBlockInfo(int32& OutRow, int32& OutCol, EBlockColor& OutColor) const;

	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	void OnBlockClicked();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	AColorSlidingPuzzle* PuzzleGame;

private:
	UPROPERTY()
	int32 Row = 0;
    
	UPROPERTY()
	int32 Col = 0;
    
	UPROPERTY()
	EBlockColor BlockColor = EBlockColor::Empty;
    
	UPROPERTY()
	bool bIsMovable = true;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Puzzle", meta = (AllowPrivateAccess = "true"))
	class UStaticMeshComponent* MeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Puzzle", meta = (AllowPrivateAccess = "true"))
	class UBoxComponent* CollisionComponent;

	UFUNCTION()
	void OnClick(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed);
};