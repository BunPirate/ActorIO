// Fill out your copyright notice in the Description page of Project Settings.


#include "LogicActors/Logic_OR.h"

#define LOCTEXT_NAMESPACE "ActorIO"

ALogic_OR::ALogic_OR()
{
	bInitialConditionA = false;
	bInitialConditionB = false;
	bConditionA = false;
	bConditionB = false;

	Icon = nullptr;

#if WITH_EDITORONLY_DATA
	ConstructorHelpers::FObjectFinderOptional<UTexture2D> SpriteTexture(TEXT("/ActorIO/AssetIcons/S_OR"));
	if (SpriteComponent && SpriteTexture.Succeeded())
	{
		SpriteComponent->SetSprite(SpriteTexture.Get());
		SpriteComponent->SetRelativeScale3D_Direct(FVector(1.0f));
	}
#endif
}

void ALogic_OR::RegisterIOEvents(FActorIOEventList& EventRegistry)
{
	EventRegistry.RegisterEvent(FActorIOEvent()
		.SetId(TEXT("ALogic_OR::OnEitherTrue"))
		.SetDisplayName(LOCTEXT("LogicOR.OnEitherTrue", "OnEitherTrue"))
		.SetTooltipText(LOCTEXT("LogicOR.OnEitherTrueTooltip", "Event fired when either Condition A or Condition B is true (or both are true)."))
		.SetMulticastDelegate(this, &OnEitherTrue));

	EventRegistry.RegisterEvent(FActorIOEvent()
		.SetId(TEXT("ALogic_OR::OnBothFalse"))
		.SetDisplayName(LOCTEXT("LogicOR.OnBothFalse", "OnBothFalse"))
		.SetTooltipText(LOCTEXT("LogicOR.OnBothFalseTooltip", "Event fired when both Condition A and Condition B are false."))
		.SetMulticastDelegate(this, &OnBothFalse));
}

void ALogic_OR::RegisterIOFunctions(FActorIOFunctionList& FunctionRegistry)
{
	FunctionRegistry.RegisterFunction(FActorIOFunction()
		.SetId(TEXT("ALogic_OR::SetConditionA"))
		.SetDisplayName(LOCTEXT("LogicOR.SetConditionA", "SetConditionA"))
		.SetTooltipText(LOCTEXT("LogicOR.SetConditionATooltip", "Set Condition A to true or false."))
		.SetFunction(TEXT("SetConditionA")));

	FunctionRegistry.RegisterFunction(FActorIOFunction()
		.SetId(TEXT("ALogic_OR::SetConditionB"))
		.SetDisplayName(LOCTEXT("LogicOR.SetConditionB", "SetConditionB"))
		.SetTooltipText(LOCTEXT("LogicOR.SetConditionBTooltip", "Set Condition B to true or false."))
		.SetFunction(TEXT("SetConditionB")));
}

void ALogic_OR::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	UWorld* MyWorld = GetWorld();
	if (MyWorld && MyWorld->IsGameWorld())
	{
		bConditionA = bInitialConditionA;
		bConditionB = bInitialConditionB;
	}
}

void ALogic_OR::SetConditionA(bool bValue)
{
	bConditionA = bValue;
	EvaluateOrGate();
}

void ALogic_OR::SetConditionB(bool bValue)
{
	bConditionB = bValue;
	EvaluateOrGate();
}

void ALogic_OR::EvaluateOrGate()
{
	if (bConditionA || bConditionB)
	{
		OnEitherTrue.Broadcast();
	}
	else
	{
		OnBothFalse.Broadcast();
	}
}

#undef LOCTEXT_NAMESPACE