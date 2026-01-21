#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"

#include "InputActionValue.h"
class UCapsuleComponent;
class UArrowComponent;
class USkeletalMeshComponent;
class USpringArmComponent;
class UCameraComponent;
class UInputMappingContext;

#include "MyPawn.generated.h"

UCLASS()
class ASSIGNMENT7_API AMyPawn : public APawn
{
	GENERATED_BODY()

public:
	AMyPawn();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pawn|Settings")
	UCapsuleComponent* CapsuleComp;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pawn|Settings")
	UArrowComponent* ArrowComp;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pawn|Settings")
	USkeletalMeshComponent* SkeletalMeshComp;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pawn|Settings")
	USpringArmComponent* SpringArmComp;
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Pawn|Settings")
	UCameraComponent* CameraComp;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	class UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float MoveSpeed = 600.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float LookSpeed = 90.f;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float LookUpSpeed = 90.f;
	float CurrentPitch = 0.f;

public:	
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	
private:
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	class UInputAction* IA_Move;
	UPROPERTY(EditDefaultsonly, Category = "Input")
	class UInputAction* IA_Look;

	void Move(const FInputActionValue& value);
	void Look(const FInputActionValue& value);
};
