// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "LogicActors/LogicActorBase.h"
#include "Logic_OR.generated.h"

/**
 * OR logic gate - outputs true if either Condition A or Condition B is true.
 */
UCLASS()
class ACTORIO_API ALogic_OR : public ALogicActorBase
{
	GENERATED_BODY()

public:

	/** Default constructor. */
	ALogic_OR();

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
	UPROPERTY(EditInstanceOnly, Category = "OR Gate")
	bool bInitialConditionA;

	/** Initial value for Condition B. */
	UPROPERTY(EditInstanceOnly, Category = "OR Gate")
	bool bInitialConditionB;

	/** Event fired when either Condition A or Condition B is true (or both are true). */
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FSimpleActionDelegate OnEitherTrue;

	/** Event fired when both Condition A and Condition B are false. */
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FSimpleActionDelegate OnBothFalse;

protected:

	/** Current state of Condition A. */
	UPROPERTY()
	bool bConditionA;

	/** Current state of Condition B. */
	UPROPERTY()
	bool bConditionB;

public:

	/** Set Condition A to true or false. */
	UFUNCTION(BlueprintCallable, Category = "LogicActors|LogicOR")
	void SetConditionA(bool bValue);

	/** Set Condition B to true or false. */
	UFUNCTION(BlueprintCallable, Category = "LogicActors|LogicOR")
	void SetConditionB(bool bValue);

	/** Evaluate the OR gate and fire the appropriate event. */
	UFUNCTION(BlueprintCallable, Category = "LogicActors|LogicOR")
	void EvaluateOrGate();

	/** Get the current state of Condition A. */
	UFUNCTION(BlueprintPure, Category = "LogicActors|LogicOR")
	bool GetConditionA() const { return bConditionA; }

	/** Get the current state of Condition B. */
	UFUNCTION(BlueprintPure, Category = "LogicActors|LogicOR")
	bool GetConditionB() const { return bConditionB; }
};