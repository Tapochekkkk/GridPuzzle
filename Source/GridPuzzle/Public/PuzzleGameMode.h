// PuzzleGameMode.h
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ColorSlidingPuzzle.h"
#include "PuzzleGameMode.generated.h"

UCLASS()
class YOURGAME_API APuzzleGameMode : public AGameModeBase
{
	GENERATED_BODY()
    
public:
	APuzzleGameMode();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

public:
	// Ссылка на игровое поле
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Puzzle")
	AColorSlidingPuzzle* PuzzleBoard;

	// Создание блоков на поле
	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	void CreatePuzzleBoard();

	// Обработка победы
	UFUNCTION(BlueprintImplementableEvent, Category = "Puzzle")
	void OnPuzzleVictory();

	// Обновление UI
	UFUNCTION(BlueprintImplementableEvent, Category = "Puzzle")
	void UpdateUI();

	// Функции-обработчики для делегатов
	UFUNCTION()
	void HandleVictory();
    
	UFUNCTION()
	void HandleBlockMoved();

private:
	// Массив блоков на поле
	UPROPERTY()
	TArray<APuzzleBlock*> PuzzleBlocks;

	// Делегаты для управления подписками
	FDelegateHandle VictoryDelegateHandle;
	FDelegateHandle BlockMovedDelegateHandle;

	// Создание одного блока
	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	APuzzleBlock* CreateBlock(int32 Row, int32 Col, EBlockColor Color, bool bIsMovable);

	// Обновление всех блоков
	UFUNCTION(BlueprintCallable, Category = "Puzzle")
	void RefreshAllBlocks();

	// Вспомогательная функция для очистки делегатов
	void ClearDelegates();
};