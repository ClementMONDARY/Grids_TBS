// Fill out your copyright notice in the Description page of Project Settings.

#include "GridPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"
#include "Grid_Base.h"
#include "InputActionValue.h"

void AGridPlayerController::BeginPlay()
{
	Super::BeginPlay();

	bAutoManageActiveCameraTarget = false;
	
	//todo get subsystem's grid reference instead : 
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
}

void AGridPlayerController::OnMove(const FInputActionValue& Value)
{
	FVector2D MoveDirection = Value.Get<FVector2D>();
	//todo
	UE_LOG(LogTemp, Log, TEXT("Direction : %s"), *MoveDirection.ToString());
}
