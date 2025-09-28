// Fill out your copyright notice in the Description page of Project Settings.


#include "LogicActors/Logic_XOR.h"

#define LOCTEXT_NAMESPACE "ActorIO"

ALogic_XOR::ALogic_XOR()
{
	bInitialConditionA = false;
	bInitialConditionB = false;
	bConditionA = false;
	bConditionB = false;

	Icon = nullptr;

#if WITH_EDITORONLY_DATA
	ConstructorHelpers::FObjectFinderOptional<UTexture2D> SpriteTexture(TEXT("/ActorIO/AssetIcons/S_XOR"));
	if (SpriteComponent && SpriteTexture.Succeeded())
	{
		SpriteComponent->SetSprite(SpriteTexture.Get());
		SpriteComponent->SetRelativeScale3D_Direct(FVector(1.0f));
	}
#endif
}

void ALogic_XOR::RegisterIOEvents(FActorIOEventList& EventRegistry)
{
	EventRegistry.RegisterEvent(FActorIOEvent()
		.SetId(TEXT("ALogic_XOR::OnExactlyOneTrue"))
		.SetDisplayName(LOCTEXT("LogicXOR.OnExactlyOneTrue", "OnExactlyOneTrue"))
		.SetTooltipText(LOCTEXT("LogicXOR.OnExactlyOneTrueTooltip", "Event fired when exactly one of Condition A or Condition B is true."))
		.SetMulticastDelegate(this, &OnExactlyOneTrue));

	EventRegistry.RegisterEvent(FActorIOEvent()
		.SetId(TEXT("ALogic_XOR::OnBothSame"))
		.SetDisplayName(LOCTEXT("LogicXOR.OnBothSame", "OnBothSame"))
		.SetTooltipText(LOCTEXT("LogicXOR.OnBothSameTooltip", "Event fired when both conditions are the same (both true or both false)."))
		.SetMulticastDelegate(this, &OnBothSame));
}

void ALogic_XOR::RegisterIOFunctions(FActorIOFunctionList& FunctionRegistry)
{
	FunctionRegistry.RegisterFunction(FActorIOFunction()
		.SetId(TEXT("ALogic_XOR::SetConditionA"))
		.SetDisplayName(LOCTEXT("LogicXOR.SetConditionA", "SetConditionA"))
		.SetTooltipText(LOCTEXT("LogicXOR.SetConditionATooltip", "Set Condition A to true or false."))
		.SetFunction(TEXT("SetConditionA")));

	FunctionRegistry.RegisterFunction(FActorIOFunction()
		.SetId(TEXT("ALogic_XOR::SetConditionB"))
		.SetDisplayName(LOCTEXT("LogicXOR.SetConditionB", "SetConditionB"))
		.SetTooltipText(LOCTEXT("LogicXOR.SetConditionBTooltip", "Set Condition B to true or false."))
		.SetFunction(TEXT("SetConditionB")));
}

void ALogic_XOR::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	UWorld* MyWorld = GetWorld();
	if (MyWorld && MyWorld->IsGameWorld())
	{
		bConditionA = bInitialConditionA;
		bConditionB = bInitialConditionB;
	}
}

void ALogic_XOR::SetConditionA(bool bValue)
{
	bConditionA = bValue;
	EvaluateXorGate();
}

void ALogic_XOR::SetConditionB(bool bValue)
{
	bConditionB = bValue;
	EvaluateXorGate();
}

void ALogic_XOR::EvaluateXorGate()
{
	if (bConditionA != bConditionB)
	{
		OnExactlyOneTrue.Broadcast();
	}
	else
	{
		OnBothSame.Broadcast();
	}
}

#undef LOCTEXT_NAMESPACE