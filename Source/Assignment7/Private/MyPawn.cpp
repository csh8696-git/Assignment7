#include "MyPawn.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/Playercontroller.h"
#include "Engine/LocalPlayer.h"
#include "MyPlayerController.h"

#include "Components/CapsuleComponent.h"
#include "Components/ArrowComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
//#include "InputAction.h"
//#include "InputMappingContext.h"


AMyPawn::AMyPawn()
{
	PrimaryActorTick.bCanEverTick = true;

	CapsuleComp = CreateDefaultSubobject<UCapsuleComponent>(TEXT("CapsuelComp"));
	SetRootComponent(CapsuleComp);
	CapsuleComp->SetCollisionProfileName(TEXT("Pawn"));

	ArrowComp = CreateDefaultSubobject<UArrowComponent>(TEXT("ArrowComp"));
	ArrowComp->SetupAttachment(CapsuleComp);
	/// Script / Engine.SkeletalMesh'/Game/Resources/Characters/Meshes/SKM_Quinn.SKM_Quinn'
	SkeletalMeshComp = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("SkeletalMeshComp"));
	SkeletalMeshComp->SetupAttachment(CapsuleComp);
	if (SkeletalMeshComp->IsSimulatingPhysics())
	{
		SkeletalMeshComp->SetSimulatePhysics(false);
	}

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArmComp"));
	SpringArmComp->SetupAttachment(CapsuleComp);
	SpringArmComp->TargetArmLength = 300.f;
	SpringArmComp->bUsePawnControlRotation = false;

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName);
	CameraComp->bUsePawnControlRotation = false;
}

void AMyPawn::BeginPlay()
{
	Super::BeginPlay();

	if (AMyPlayerController* PC = Cast<AMyPlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void AMyPawn::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AMyPawn::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		EnhancedInput->BindAction(IA_Move, ETriggerEvent::Triggered, this, &AMyPawn::Move);
		EnhancedInput->BindAction(IA_Look, ETriggerEvent::Triggered, this, &AMyPawn::Look);
	}
}

void AMyPawn::Move(const FInputActionValue& value)
{
	const FVector2D MoveInput = value.Get<FVector2D>();

	if (MoveInput.IsNearlyZero()) { return; }

	const float Deltatime = GetWorld()->GetDeltaSeconds();

	FRotator YawRotation(0.f, SpringArmComp->GetComponentRotation().Yaw, 0.f);

	FVector Forward = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::X);
	FVector Right   = FRotationMatrix(YawRotation).GetUnitAxis(EAxis::Y);

	FVector MoveDirection = (Forward * MoveInput.X) + (Right * MoveInput.Y);

	AddActorLocalOffset(MoveDirection.GetSafeNormal() * MoveSpeed * Deltatime, true);
}

void AMyPawn::Look(const FInputActionValue& value)
{
	const FVector2D LookInput = value.Get<FVector2d>();
	const float Deltatime = GetWorld()->GetDeltaSeconds();

	AddActorWorldRotation(FRotator(0.f, LookInput.X * LookSpeed * Deltatime, 0.f));

	CurrentPitch += LookInput.Y * LookUpSpeed * Deltatime;
	CurrentPitch = FMath::Clamp(CurrentPitch, -80.f, 80.f);

	SpringArmComp->SetRelativeRotation(FRotator(-CurrentPitch, 0.f, 0.f));
}

/* //폰을 기준으로 움직이고 화면이동을 하는 구현부
void AMyPawn::Move(const FInputActionValue& value)
{
	const FVector2D MoveInput = value.Get<FVector2D>();

	if (MoveInput.IsNearlyZero()) { return; }

	const float Deltatime = GetWorld()->GetDeltaSeconds();

	FVector Forward = GetActorForwardVector();
	FVector Right = GetActorRightVector();

	Forward.Z = 0.f;
	Right.Z = 0.f;

	FVector MoveDirection = (Forward * MoveInput.X) + (Right * MoveInput.Y);

	AddActorLocalOffset(MoveDirection.GetSafeNormal() * MoveSpeed * Deltatime, true);
}
void AMyPawn::Look(const FInputActionValue& value)
{
	const FVector2D LookInput = value.Get<FVector2d>();
	const float Deltatime = GetWorld()->GetDeltaSeconds();

	float YawDelta = LookInput.X * LookSpeed * Deltatime;
	AddActorLocalRotation(FRotator(0.f, YawDelta, 0.f));

	CurrentPitch += LookInput.Y * LookUpSpeed * Deltatime;
	CurrentPitch = FMath::Clamp(CurrentPitch, -80.f, 80.f);

	SpringArmComp->SetRelativeRotation(FRotator(CurrentPitch, 0.f, 0.f));
}
*/
