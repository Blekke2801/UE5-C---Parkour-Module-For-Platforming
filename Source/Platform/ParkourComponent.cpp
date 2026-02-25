// Fill out your copyright notice in the Description page of Project Settings.

#include "DrawDebugHelpers.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "ParkourComponent.h"
#include "PlatformCharacter.h"

// Sets default values for this component's properties
UParkourComponent::UParkourComponent()
{
	PrimaryComponentTick.bCanEverTick = true;

}

// Called when the game starts
void UParkourComponent::BeginPlay()
{
	Super::BeginPlay();

	CharacterOwner = Cast<ACharacter>(GetOwner());
	PCharacterOwner = CharacterOwner ? Cast<APlatformCharacter>(CharacterOwner) : nullptr;
	MoveComp = CharacterOwner ? CharacterOwner->GetCharacterMovement() : nullptr;
	
}

// Called every frame
void UParkourComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!CanWallRun()) {
		if (IsWallRunning) {
			IsWallRunning = false;
			FTimerHandle CartoonFallEffect;
			GetWorld()->GetTimerManager().SetTimer(CartoonFallEffect, this, &UParkourComponent::StopWallRun, 0.5f, false);
		}
		return;
	}

	if(!IsWallRunning)
		StartWallRun();

	FVector WallNormal = SideWallCheck()->ImpactNormal;

	UpdateWallRun(WallNormal, DeltaTime);
}

// Dash functions
void UParkourComponent::TryDash()
{
	// Dashing check
	if (IsDashing || IsStunned) return;

	// Character getter
	if (!CharacterOwner) return;

	FHitResult Hit;
	FVector Start = CharacterOwner->GetActorLocation();
	FVector End = Start + (CharacterOwner->GetActorForwardVector() * DashDistance);
	
	FCollisionQueryParams Params;
	Params.AddIgnoredActor(CharacterOwner);

	bool bWallFound = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);

	if (!bWallFound || Hit.Distance > DashDistance)
	{
		Dash();
	}
	else if(DashStun)
		Dash(true);

}

void UParkourComponent::Dash(const bool wallClose)
{
	if (!CharacterOwner) return;

	IsDashing = true;

	FVector DashVelocity = CharacterOwner->GetActorForwardVector() * DashForce;
	CharacterOwner->LaunchCharacter(DashVelocity, true, true);

	FTimerHandle Cooldown;
	if (wallClose)
	{
		IsStunned = true;
		GetWorld()->GetTimerManager().SetTimer(Cooldown, this, &UParkourComponent::ResetDash, 2.f, false);
	}
	else
		GetWorld()->GetTimerManager().SetTimer(Cooldown, this, &UParkourComponent::ResetDash, 0.5f, false);
}

void UParkourComponent::ResetDash()
{
	IsDashing = false;
	IsStunned = false;
}

// Wall checker support function
TOptional<FHitResult> UParkourComponent::SideWallCheck()
{
	if (!CharacterOwner) return {};

	float TraceDistance = 60.f;
	FHitResult HitF;
	FHitResult HitL;
	FHitResult HitR;
	FVector Start = CharacterOwner->GetActorLocation() + FVector(0.f, 0.f, 70.f);
	FVector EndF = Start + (CharacterOwner->GetActorForwardVector() * TraceDistance);
	FVector EndL = Start + (CharacterOwner->GetActorRightVector() * TraceDistance);
	FVector EndR = Start + (-CharacterOwner->GetActorRightVector() * TraceDistance);

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(CharacterOwner);

	if (GetWorld()->LineTraceSingleByChannel(HitF, Start, EndF, ECC_Visibility, Params))
		return HitF;
	if (GetWorld()->LineTraceSingleByChannel(HitR, Start, EndR, ECC_Visibility, Params))
		return HitR;
	if (GetWorld()->LineTraceSingleByChannel(HitL, Start, EndL, ECC_Visibility, Params))
		return HitL;

	return {};
}

// Wall jump functions
void UParkourComponent::WallJump(const FVector Wall)
{
	if (!CharacterOwner) return;

	FVector WallDir = Wall * 1.5f;
	FVector ForwardDir = CharacterOwner->GetActorForwardVector() * 1.0f;
	FVector JumpDir = (Wall * 1.5f) + FVector(0, 0, 1.2f);
	JumpDir.Normalize();

	float JumpForce = 800.f;
	CharacterOwner->LaunchCharacter(JumpDir * JumpForce, true, true);
}

void UParkourComponent::TryWallJump()
{
	if (!CharacterOwner) return;

	TOptional<FHitResult> Wall = SideWallCheck();
	if (!MoveComp->IsFalling() || !Wall.IsSet()) return;

	WallJump(Wall->ImpactNormal);
}

// Vault functions
void UParkourComponent::TryVault()
{
	if (!CharacterOwner) return;

	FHitResult HitL;
	FHitResult HitH;
	FVector StartHead = CharacterOwner->GetActorLocation() + FVector(0.f, 0.f, 70.f);
	FVector StartLegs = CharacterOwner->GetActorLocation() - FVector(0.f, 0.f, 50.f);

	float TraceLength = 100.f;
	FVector Forward = CharacterOwner->GetActorForwardVector();
	FVector EndHead = StartHead + (Forward * TraceLength);
	FVector EndLegs = StartLegs + (Forward * TraceLength);

	FCollisionQueryParams Params;
	Params.AddIgnoredActor(CharacterOwner);

	bool bHitH = GetWorld()->LineTraceSingleByChannel(HitH, StartHead, EndHead, ECC_Visibility, Params);
	bool bHitL = GetWorld()->LineTraceSingleByChannel(HitL, StartLegs, EndLegs, ECC_Visibility, Params);

	//controlli di debug
	DrawDebugLine(GetWorld(), StartHead, EndHead, bHitH ? FColor::Red : FColor::Green, false, 1.f);
	DrawDebugLine(GetWorld(), StartLegs, EndLegs, bHitL ? FColor::Red : FColor::Green, false, 1.f);

	if (bHitL)
	{
		if (!bHitH || (HitH.Distance - HitL.Distance) >= 30.f)
		{
			Vault();
		}
	}
}

void UParkourComponent::Vault()
{
	FVector VaultImpulse = (CharacterOwner->GetActorUpVector() * 500.f) + (CharacterOwner->GetActorForwardVector() * 300.f);
	CharacterOwner->LaunchCharacter(VaultImpulse, true, true);
}

// WallRun functions
bool UParkourComponent::CanWallRun()
{
	if ((!CharacterOwner || !PCharacterOwner || !MoveComp) ||
		(!PCharacterOwner->HasMagneticGloves() || !MoveComp->IsFalling())) return false;
	
	TOptional<FHitResult> Hit = SideWallCheck();

	if (!Hit.IsSet() || !Hit.GetValue().GetActor()->ActorHasTag(TEXT("Magnetic"))) return false;

	return true;
}

void UParkourComponent::StartWallRun()
{
	IsWallRunning = true;

	MoveComp->GravityScale = 0.f;
	MoveComp->Velocity.Z = 0.f;
}

void UParkourComponent::UpdateWallRun(FVector WallNormal, float DeltaTime)
{
	// Check if the player is going forward
	float ForwardInput = CharacterOwner->GetInputAxisValue("MoveForward");

	// Calculate the direction of the movement along the wall
	FVector MoveDirection = FVector::CrossProduct(WallNormal, FVector::UpVector);

	if (FVector::DotProduct(MoveDirection, CharacterOwner->GetActorForwardVector()) < 0)
	{
		MoveDirection = -MoveDirection;
	}

	FRotator WantedRotation;

	// If the character moves, the gravity is set to zero, this is because the running motion is applying force upwards too, balancing the fall
	// If the character stops, instead, this force is not present, so it starts falling, forcing the player to either run or jump away
	// TO Balance: if it doesn't give a "good feeling" while testing in game, change to the opposite
	if (!FMath::IsNearlyZero(ForwardInput))
	{
		MoveComp->GravityScale = 0.f;
		FVector NewSpeed = MoveDirection * WallRunSpeed * ForwardInput;
		NewSpeed.Z = MoveComp->Velocity.Z;
		MoveComp->Velocity = NewSpeed;

		WantedRotation = MoveDirection.Rotation();
	}
	else
	{
		MoveComp->GravityScale = 0.1f;
		MoveComp->Velocity.X = 0.f;
		MoveComp->Velocity.Y = 0.f;

		// Facing the wall to let the player wall jump
		WantedRotation = (-WallNormal).Rotation();
	}

	FRotator CurrentRotation = CharacterOwner->GetActorRotation();
	FRotator NextStepRot = FMath::RInterpTo(CurrentRotation, WantedRotation, DeltaTime, 10.f);
	CharacterOwner->SetActorRotation(NextStepRot);
}

void UParkourComponent::StopWallRun() 
{
	MoveComp->GravityScale = 1.f;
}
