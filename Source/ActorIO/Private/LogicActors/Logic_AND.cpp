// Fill out your copyright notice in the Description page of Project Settings.


#include "LogicActors/Logic_AND.h"

#define LOCTEXT_NAMESPACE "ActorIO"

ALogic_AND::ALogic_AND()
{
	bInitialConditionA = false;
	bInitialConditionB = false;
	bConditionA = false;
	bConditionB = false;

	Icon = nullptr;

#if WITH_EDITORONLY_DATA
	ConstructorHelpers::FObjectFinderOptional<UTexture2D> SpriteTexture(TEXT("/ActorIO/AssetIcons/S_AND"));
	if (SpriteComponent && SpriteTexture.Succeeded())
	{
		SpriteComponent->SetSprite(SpriteTexture.Get());
		SpriteComponent->SetRelativeScale3D_Direct(FVector(1.0f));
	}
#endif
}

void ALogic_AND::RegisterIOEvents(FActorIOEventList& EventRegistry)
{
	EventRegistry.RegisterEvent(FActorIOEvent()
		.SetId(TEXT("ALogic_AND::OnBothTrue"))
		.SetDisplayName(LOCTEXT("LogicAND.OnBothTrue", "OnBothTrue"))
		.SetTooltipText(LOCTEXT("LogicAND.OnBothTrueTooltip", "Event fired when both Condition A and Condition B are true."))
		.SetMulticastDelegate(this, &OnBothTrue));

	EventRegistry.RegisterEvent(FActorIOEvent()
		.SetId(TEXT("ALogic_AND::OnNotBothTrue"))
		.SetDisplayName(LOCTEXT("LogicAND.OnNotBothTrue", "OnNotBothTrue"))
		.SetTooltipText(LOCTEXT("LogicAND.OnNotBothTrueTooltip", "Event fired when either Condition A or Condition B is false (or both are false)."))
		.SetMulticastDelegate(this, &OnNotBothTrue));
}

void ALogic_AND::RegisterIOFunctions(FActorIOFunctionList& FunctionRegistry)
{
	FunctionRegistry.RegisterFunction(FActorIOFunction()
		.SetId(TEXT("ALogic_AND::SetConditionA"))
		.SetDisplayName(LOCTEXT("LogicAND.SetConditionA", "SetConditionA"))
		.SetTooltipText(LOCTEXT("LogicAND.SetConditionATooltip", "Set Condition A to true or false."))
		.SetFunction(TEXT("SetConditionA")));

	FunctionRegistry.RegisterFunction(FActorIOFunction()
		.SetId(TEXT("ALogic_AND::SetConditionB"))
		.SetDisplayName(LOCTEXT("LogicAND.SetConditionB", "SetConditionB"))
		.SetTooltipText(LOCTEXT("LogicAND.SetConditionBTooltip", "Set Condition B to true or false."))
		.SetFunction(TEXT("SetConditionB")));
}

void ALogic_AND::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	UWorld* MyWorld = GetWorld();
	if (MyWorld && MyWorld->IsGameWorld())
	{
		bConditionA = bInitialConditionA;
		bConditionB = bInitialConditionB;
	}
}

void ALogic_AND::SetConditionA(bool bValue)
{
	bConditionA = bValue;
	EvaluateAndGate();
}

void ALogic_AND::SetConditionB(bool bValue)
{
	bConditionB = bValue;
	EvaluateAndGate();
}

void ALogic_AND::EvaluateAndGate()
{
	if (bConditionA && bConditionB)
	{
		OnBothTrue.Broadcast();
	}
	else
	{
		OnNotBothTrue.Broadcast();
	}
}

#undef LOCTEXT_NAMESPACE

