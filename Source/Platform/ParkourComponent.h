// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ParkourComponent.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class PLATFORM_API UParkourComponent : public UActorComponent
{
	GENERATED_BODY()

public:	
	// Sets default values for this component's properties
	UParkourComponent();

	// Function that, when the input is activated, checks if a Dash is possible, if not, it does nothing
	UFUNCTION(BlueprintCallable, Category = "Parkour")
	void TryDash();

	// Function that, when the input is activated, checks if a wall jump is possible, if not, it does nothing
	UFUNCTION(BlueprintCallable, Category = "Parkour")
	void TryWallJump();

	UFUNCTION(BlueprintCallable, Category = "Parkour")
	void TryVault();

	UFUNCTION(BlueprintCallable, Category = "Parkour")
	bool CanWallRun();

protected:
	// Character Owner
	UPROPERTY()
	class ACharacter* CharacterOwner;

	UPROPERTY()
	class APlatformCharacter* PCharacterOwner;

	UPROPERTY()
	class UCharacterMovementComponent* MoveComp;

	// Dash Properties
	// Dash force attribute
	UPROPERTY(EditAnywhere, Category = "Parkour - Settings")
	float DashForce = 2000.f;

	// Dash distance attribute
	UPROPERTY(EditAnywhere, Category = "Parkour - Settings")
	float DashDistance = 500.f;

	// Dash stun attribute, if it's true, when the char dashes direct to a wall, he get slowness for 2 seconds (he cannot dash)
	UPROPERTY(EditAnywhere, Category = "Parkour - Settings")
	bool DashStun = true;

	// WallRun properties
	UPROPERTY(EditAnywhere, Category = "Parkour - Settings")
	float WallRunSpeed = 800.f;

protected:
	// Called when the game starts
	virtual void BeginPlay() override;

	// The actual logic of the dash
	void Dash(const bool wallClose = false);

	// Checks where's the wall
	TOptional<FHitResult> SideWallCheck();

	// The actual logic of the wall jump
	void WallJump(const FVector Wall);

	// The actual logic of vaulting
	void Vault();

	// The actual logic of the wall run
	void UpdateWallRun(FVector WallNormal, float DeltaTime);

private:
	// Dash check, to avoid infinite dashes 
	bool IsDashing = false;

	// Stun check, to avoid a dash while in slowness state
	bool IsStunned = false;

	// Wall run check
	bool IsWallRunning = false;

	UFUNCTION()
	void ResetDash();

	UFUNCTION()
	void StartWallRun();

	UFUNCTION()
	void StopWallRun();

public:	
	// Called every frame
	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
		
};
