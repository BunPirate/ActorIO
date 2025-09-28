// Fill out your copyright notice in the Description page of Project Settings.


#include "LogicActors/Logic_NAND.h"

#define LOCTEXT_NAMESPACE "ActorIO"

ALogic_NAND::ALogic_NAND()
{
	bInitialConditionA = false;
	bInitialConditionB = false;
	bConditionA = false;
	bConditionB = false;

	Icon = nullptr;

#if WITH_EDITORONLY_DATA
	ConstructorHelpers::FObjectFinderOptional<UTexture2D> SpriteTexture(TEXT("/ActorIO/AssetIcons/S_NAND"));
	if (SpriteComponent && SpriteTexture.Succeeded())
	{
		SpriteComponent->SetSprite(SpriteTexture.Get());
		SpriteComponent->SetRelativeScale3D_Direct(FVector(1.0f));
	}
#endif
}

void ALogic_NAND::RegisterIOEvents(FActorIOEventList& EventRegistry)
{
	EventRegistry.RegisterEvent(FActorIOEvent()
		.SetId(TEXT("ALogic_NAND::OnNandTrue"))
		.SetDisplayName(LOCTEXT("LogicNAND.OnNandTrue", "OnNandTrue"))
		.SetTooltipText(LOCTEXT("LogicNAND.OnNandTrueTooltip", "Event fired when the NAND result is true (NOT both conditions being true)."))
		.SetMulticastDelegate(this, &OnNandTrue));

	EventRegistry.RegisterEvent(FActorIOEvent()
		.SetId(TEXT("ALogic_NAND::OnNandFalse"))
		.SetDisplayName(LOCTEXT("LogicNAND.OnNandFalse", "OnNandFalse"))
		.SetTooltipText(LOCTEXT("LogicNAND.OnNandFalseTooltip", "Event fired when the NAND result is false (both conditions are true)."))
		.SetMulticastDelegate(this, &OnNandFalse));
}

void ALogic_NAND::RegisterIOFunctions(FActorIOFunctionList& FunctionRegistry)
{
	FunctionRegistry.RegisterFunction(FActorIOFunction()
		.SetId(TEXT("ALogic_NAND::SetConditionA"))
		.SetDisplayName(LOCTEXT("LogicNAND.SetConditionA", "SetConditionA"))
		.SetTooltipText(LOCTEXT("LogicNAND.SetConditionATooltip", "Set Condition A to true or false."))
		.SetFunction(TEXT("SetConditionA")));

	FunctionRegistry.RegisterFunction(FActorIOFunction()
		.SetId(TEXT("ALogic_NAND::SetConditionB"))
		.SetDisplayName(LOCTEXT("LogicNAND.SetConditionB", "SetConditionB"))
		.SetTooltipText(LOCTEXT("LogicNAND.SetConditionBTooltip", "Set Condition B to true or false."))
		.SetFunction(TEXT("SetConditionB")));
}

void ALogic_NAND::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	UWorld* MyWorld = GetWorld();
	if (MyWorld && MyWorld->IsGameWorld())
	{
		bConditionA = bInitialConditionA;
		bConditionB = bInitialConditionB;
	}
}

void ALogic_NAND::SetConditionA(bool bValue)
{
	bConditionA = bValue;
	EvaluateNandGate();
}

void ALogic_NAND::SetConditionB(bool bValue)
{
	bConditionB = bValue;
	EvaluateNandGate();
}

void ALogic_NAND::EvaluateNandGate()
{
	if (!(bConditionA && bConditionB))
	{
		OnNandTrue.Broadcast();
	}
	else
	{
		OnNandFalse.Broadcast();
	}
}

#undef LOCTEXT_NAMESPACE