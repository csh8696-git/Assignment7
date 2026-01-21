#include "MyPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"

AMyPlayerController::AMyPlayerController()
	: InputMappingContext(nullptr)
	//MoveAction(nullptr),
	//LookAction(nullptr),
	//StartJumpAction(nullptr),
	//StopJumpAction(nullptr),
	//StartSprintAction(nullptr),
	//StopSprintAction(nullptr)
{

}

void AMyPlayerController::Move(const FInputActionValue& value)
{
	MoveInput = value.Get<FVector2D>();
}

void AMyPlayerController::Look(const FInputActionValue& value)
{
	LookInput = value.Get<FVector2D>();
}


void AMyPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* SubSystem =
			LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (InputMappingContext)
			{
				SubSystem->AddMappingContext(InputMappingContext, 0);
			}
		}
	}
}