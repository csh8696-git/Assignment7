#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

#include "InputActionValue.h"
class UInputMappingContext;
class UInputAction;

#include "MyPlayerController.generated.h"

/**
 * 
 */
UCLASS()
class ASSIGNMENT7_API AMyPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:
	AMyPlayerController();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputMappingContext* InputMappingContext;
	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	//UInputAction* MoveAction;
	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	//UInputAction* LookAction;
	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	//UInputAction* StartJumpAction;
	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	//UInputAction* StopJumpAction;
	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	//UInputAction* StartSprintAction;
	//UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	//UInputAction* StopSprintAction;

	void Move(const FInputActionValue& value);
	void Look(const FInputActionValue& value);

	FORCEINLINE FVector2D GetMoveInput() const { return MoveInput; }
	FORCEINLINE FVector2D GetLookInput() const { return LookInput; }

protected:
	virtual void BeginPlay() override;
	FVector2D MoveInput;
	FVector2D LookInput;
};
