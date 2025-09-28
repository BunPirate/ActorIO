// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "LogicActors/LogicActorBase.h"
#include "Logic_NOT.generated.h"

/**
 * NOT logic gate - inverts the input condition.
 */
UCLASS()
class ACTORIO_API ALogic_NOT : public ALogicActorBase
{
	GENERATED_BODY()

public:

	/** Default constructor. */
	ALogic_NOT();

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

	/** Initial value for the input condition. */
	UPROPERTY(EditInstanceOnly, Category = "NOT Gate")
	bool bInitialCondition;

	/** Event fired when the inverted condition is true (input is false). */
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FSimpleActionDelegate OnInvertedTrue;

	/** Event fired when the inverted condition is false (input is true). */
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FSimpleActionDelegate OnInvertedFalse;

protected:

	/** Current state of the input condition. */
	UPROPERTY()
	bool bCondition;

public:

	/** Set the input condition to true or false. */
	UFUNCTION(BlueprintCallable, Category = "LogicActors|LogicNOT")
	void SetCondition(bool bValue);

	/** Evaluate the NOT gate and fire the appropriate event. */
	UFUNCTION(BlueprintCallable, Category = "LogicActors|LogicNOT")
	void EvaluateNotGate();

	/** Get the current state of the input condition. */
	UFUNCTION(BlueprintPure, Category = "LogicActors|LogicNOT")
	bool GetCondition() const { return bCondition; }

	/** Get the inverted state of the input condition. */
	UFUNCTION(BlueprintPure, Category = "LogicActors|LogicNOT")
	bool GetInvertedCondition() const { return !bCondition; }
};