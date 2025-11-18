// Fill out your copyright notice in the Description page of Project Settings.


#include "PChar.h"
#include "Camera/CameraComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/KismetMathLibrary.h"

// Sets default values
APChar::APChar()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("FirstPersonMesh"));
	FirstPersonMesh->SetupAttachment(GetMesh());

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(FirstPersonMesh);
	Camera->AddRelativeLocation(FVector(0, 10.0f, GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight()*1.88));
	Camera->AddRelativeRotation(FRotator(0, 90.0f, 0));

	GetMesh()->AddRelativeLocation(FVector(-20.0f, 0.0f, -GetCapsuleComponent()->GetUnscaledCapsuleHalfHeight()));
	GetMesh()->AddRelativeRotation(FRotator(0, -90.0f, 0));
}

// Called when the game starts or when spawned
void APChar::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void APChar::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

// Called to bind functionality to input
void APChar::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}

void APChar::Move(float Forward, float Right)
{
	const FRotator CharRotation = FRotator(GetController()->GetControlRotation());
	const FRotator CharRotationYaw = FRotator(0, CharRotation.Yaw, 0);
	
	const FVector ForwardVector = UKismetMathLibrary::GetForwardVector(CharRotationYaw);
	AddMovementInput(ForwardVector, Forward);

	const FVector RightVector = UKismetMathLibrary::GetRightVector(CharRotationYaw);
	AddMovementInput(RightVector, Right);
}

void APChar::Aim(float Pitch, float Yaw)
{
	AddControllerPitchInput(Pitch);
	AddControllerYawInput(Yaw);
}

