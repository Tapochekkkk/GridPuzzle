// PuzzleBlock.cpp
#include "PuzzleBlock.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Engine/Engine.h"
#include "Kismet/GameplayStatics.h"

APuzzleBlock::APuzzleBlock()
{
	PrimaryActorTick.bCanEverTick = true;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;
    
	CollisionComponent = CreateDefaultSubobject<UBoxComponent>(TEXT("CollisionComponent"));
	CollisionComponent->SetupAttachment(RootComponent);
	CollisionComponent->OnClicked.AddDynamic(this, &APuzzleBlock::OnClick);
}

void APuzzleBlock::BeginPlay()
{
	Super::BeginPlay();
	UpdateVisuals();
}

void APuzzleBlock::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void APuzzleBlock::InitializeBlock(int32 InRow, int32 InCol, EBlockColor InColor, bool bInIsMovable)
{
	Row = InRow;
	Col = InCol;
	BlockColor = InColor;
	bIsMovable = bInIsMovable;
	UpdateVisuals();
}

void APuzzleBlock::GetBlockInfo(int32& OutRow, int32& OutCol, EBlockColor& OutColor) const
{
	OutRow = Row;
	OutCol = Col;
	OutColor = BlockColor;
}

void APuzzleBlock::OnBlockClicked()
{
	if (!PuzzleGame || !bIsMovable || BlockColor == EBlockColor::Empty)
		return;
    
	if (PuzzleGame->TryMoveBlock(Row, Col))
	{
		UpdateVisuals();
	}
}

void APuzzleBlock::OnClick(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed)
{
	OnBlockClicked();
}