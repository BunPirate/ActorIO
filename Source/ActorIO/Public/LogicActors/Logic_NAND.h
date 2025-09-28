// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "LogicActors/LogicActorBase.h"
#include "Logic_NAND.generated.h"

/**
 * NAND logic gate - outputs false only when both Condition A and Condition B are true.
 * NAND is the inverse of AND.
 */
UCLASS()
class ACTORIO_API ALogic_NAND : public ALogicActorBase
{
	GENERATED_BODY()

public:

	/** Default constructor. */
	ALogic_NAND();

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
	UPROPERTY(EditInstanceOnly, Category = "NAND Gate")
	bool bInitialConditionA;

	/** Initial value for Condition B. */
	UPROPERTY(EditInstanceOnly, Category = "NAND Gate")
	bool bInitialConditionB;

	/** Event fired when the NAND result is true (NOT both conditions being true). */
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FSimpleActionDelegate OnNandTrue;

	/** Event fired when the NAND result is false (both conditions are true). */
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FSimpleActionDelegate OnNandFalse;

protected:

	/** Current state of Condition A. */
	UPROPERTY()
	bool bConditionA;

	/** Current state of Condition B. */
	UPROPERTY()
	bool bConditionB;

public:

	/** Set Condition A to true or false. */
	UFUNCTION(BlueprintCallable, Category = "LogicActors|LogicNAND")
	void SetConditionA(bool bValue);

	/** Set Condition B to true or false. */
	UFUNCTION(BlueprintCallable, Category = "LogicActors|LogicNAND")
	void SetConditionB(bool bValue);

	/** Evaluate the NAND gate and fire the appropriate event. */
	UFUNCTION(BlueprintCallable, Category = "LogicActors|LogicNAND")
	void EvaluateNandGate();

	/** Get the current state of Condition A. */
	UFUNCTION(BlueprintPure, Category = "LogicActors|LogicNAND")
	bool GetConditionA() const { return bConditionA; }

	/** Get the current state of Condition B. */
	UFUNCTION(BlueprintPure, Category = "LogicActors|LogicNAND")
	bool GetConditionB() const { return bConditionB; }

	/** Get the NAND result (NOT of AND). */
	UFUNCTION(BlueprintPure, Category = "LogicActors|LogicNAND")
	bool GetNandResult() const { return !(bConditionA && bConditionB); }
};