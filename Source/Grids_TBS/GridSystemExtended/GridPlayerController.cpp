// Fill out your copyright notice in the Description page of Project Settings.

#include "GridPlayerController.h"

#include "EngineUtils.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "GridSubsystem_Base.h"
#include "Grid_Base.h"
#include "InputActionValue.h"
#include "PlayerEntity.h"

void AGridPlayerController::BeginPlay()
{
	Super::BeginPlay();

	bAutoManageActiveCameraTarget = false;
	
	SetViewTarget(AGrid_Base::FindInWorld(GetWorld()));
	
	if (auto* Input = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		Input->AddMappingContext(MappingContext, 0);
}

void AGridPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();
	auto* Input = CastChecked<UEnhancedInputComponent>(InputComponent);
	//Bind actions 
	Input->BindAction(MoveAction, ETriggerEvent::Started, this, &AGridPlayerController::OnMove);
	Input->BindAction(SwapAction, ETriggerEvent::Started, this, &AGridPlayerController::OnSwap);
}

void AGridPlayerController::OnMove(const FInputActionValue& Value)
{
	UWorld* World = GetWorld();
	UGridSubsystem_Base* GridController = World->GetSubsystem<UGridSubsystem_Base>();
	
	FVector2D MoveDirection = Value.Get<FVector2D>();
	
	GridController->TryMoveEntity(GridController->PossessedPlayer, MoveDirection);

	UE_LOG(LogTemp, Log, TEXT("Direction : %s"), *MoveDirection.ToString());
}

void AGridPlayerController::OnSwap()
{
	UWorld* World = GetWorld();
	UGridSubsystem_Base* GridController = World->GetSubsystem<UGridSubsystem_Base>();

	GridController->TrySwapPlayer();
}
