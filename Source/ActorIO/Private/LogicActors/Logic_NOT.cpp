// Fill out your copyright notice in the Description page of Project Settings.


#include "LogicActors/Logic_NOT.h"

#define LOCTEXT_NAMESPACE "ActorIO"

ALogic_NOT::ALogic_NOT()
{
	bInitialCondition = false;
	bCondition = false;

	Icon = nullptr;

#if WITH_EDITORONLY_DATA
	ConstructorHelpers::FObjectFinderOptional<UTexture2D> SpriteTexture(TEXT("/ActorIO/AssetIcons/S_NOT"));
	if (SpriteComponent && SpriteTexture.Succeeded())
	{
		SpriteComponent->SetSprite(SpriteTexture.Get());
		SpriteComponent->SetRelativeScale3D_Direct(FVector(1.0f));
	}
#endif
}

void ALogic_NOT::RegisterIOEvents(FActorIOEventList& EventRegistry)
{
	EventRegistry.RegisterEvent(FActorIOEvent()
		.SetId(TEXT("ALogic_NOT::OnInvertedTrue"))
		.SetDisplayName(LOCTEXT("LogicNOT.OnInvertedTrue", "OnInvertedTrue"))
		.SetTooltipText(LOCTEXT("LogicNOT.OnInvertedTrueTooltip", "Event fired when the inverted condition is true (input is false)."))
		.SetMulticastDelegate(this, &OnInvertedTrue));

	EventRegistry.RegisterEvent(FActorIOEvent()
		.SetId(TEXT("ALogic_NOT::OnInvertedFalse"))
		.SetDisplayName(LOCTEXT("LogicNOT.OnInvertedFalse", "OnInvertedFalse"))
		.SetTooltipText(LOCTEXT("LogicNOT.OnInvertedFalseTooltip", "Event fired when the inverted condition is false (input is true)."))
		.SetMulticastDelegate(this, &OnInvertedFalse));
}

void ALogic_NOT::RegisterIOFunctions(FActorIOFunctionList& FunctionRegistry)
{
	FunctionRegistry.RegisterFunction(FActorIOFunction()
		.SetId(TEXT("ALogic_NOT::SetCondition"))
		.SetDisplayName(LOCTEXT("LogicNOT.SetCondition", "SetCondition"))
		.SetTooltipText(LOCTEXT("LogicNOT.SetConditionTooltip", "Set the input condition to true or false."))
		.SetFunction(TEXT("SetCondition")));
}

void ALogic_NOT::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	UWorld* MyWorld = GetWorld();
	if (MyWorld && MyWorld->IsGameWorld())
	{
		bCondition = bInitialCondition;
	}
}

void ALogic_NOT::SetCondition(bool bValue)
{
	bCondition = bValue;
	EvaluateNotGate();
}

void ALogic_NOT::EvaluateNotGate()
{
	if (!bCondition)
	{
		OnInvertedTrue.Broadcast();
	}
	else
	{
		OnInvertedFalse.Broadcast();
	}
}

#undef LOCTEXT_NAMESPACE