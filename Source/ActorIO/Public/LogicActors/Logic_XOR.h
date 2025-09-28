// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "LogicActors/LogicActorBase.h"
#include "Logic_XOR.generated.h"

/**
 * XOR logic gate - outputs true if exactly one of Condition A or Condition B is true.
 */
UCLASS()
class ACTORIO_API ALogic_XOR : public ALogicActorBase
{
	GENERATED_BODY()

public:

	/** Default constructor. */
	ALogic_XOR();

	/** Icon for the actor. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Actor IO")
	UTexture2D* Icon;

protected:

	//~ Begin ALogicActorBase Interface
	virtual void RegisterIOEvents(FActorIOEventList& EventRegistry) override;
	virtual void RegisterIOFunctions(FActorIOFunctionList& FunctionRegistry) override;
	virtual void PostInitializeComponents() override;
	//~ End ALogicActorBase Interface

public:

	/** Initial value for Condition A. */
	UPROPERTY(EditInstanceOnly, Category = "XOR Gate")
	bool bInitialConditionA;

	/** Initial value for Condition B. */
	UPROPERTY(EditInstanceOnly, Category = "XOR Gate")
	bool bInitialConditionB;

	/** Event fired when exactly one of Condition A or Condition B is true. */
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FSimpleActionDelegate OnExactlyOneTrue;

	/** Event fired when both conditions are the same (both true or both false). */
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FSimpleActionDelegate OnBothSame;

protected:

	/** Current state of Condition A. */
	UPROPERTY()
	bool bConditionA;

	/** Current state of Condition B. */
	UPROPERTY()
	bool bConditionB;

public:

	/** Set Condition A to true or false. */
	UFUNCTION(BlueprintCallable, Category = "LogicActors|LogicXOR")
	void SetConditionA(bool bValue);

	/** Set Condition B to true or false. */
	UFUNCTION(BlueprintCallable, Category = "LogicActors|LogicXOR")
	void SetConditionB(bool bValue);

	/** Evaluate the XOR gate and fire the appropriate event. */
	UFUNCTION(BlueprintCallable, Category = "LogicActors|LogicXOR")
	void EvaluateXorGate();

	/** Get the current state of Condition A. */
	UFUNCTION(BlueprintPure, Category = "LogicActors|LogicXOR")
	bool GetConditionA() const { return bConditionA; }

	/** Get the current state of Condition B. */
	UFUNCTION(BlueprintPure, Category = "LogicActors|LogicXOR")
	bool GetConditionB() const { return bConditionB; }
};