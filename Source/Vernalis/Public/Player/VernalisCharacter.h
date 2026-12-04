#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "VernalisCharacter.generated.h"

class AVernalisPlant;
class UCameraComponent;
class UInputAction;
class UInputMappingContext;
struct FInputActionValue;

/**
 * First-person linewalker. Input actions and key bindings are built in code,
 * so no input assets are needed:
 *   WASD move, mouse look, Space jump, Shift sprint,
 *   E wake / tend the plant you are looking at, Tab herbarium.
 */
UCLASS()
class VERNALIS_API AVernalisCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AVernalisCharacter();

	virtual void Tick(float DeltaSeconds) override;
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;

	/** Plant under the crosshair within reach, if any. */
	UFUNCTION(BlueprintPure, Category = "Vernalis|Player")
	AVernalisPlant* GetFocusedPlant() const;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Vernalis|Player")
	TObjectPtr<UCameraComponent> Camera;

	UPROPERTY(EditDefaultsOnly, Category = "Vernalis|Player")
	float InteractRange = 320.f;

	UPROPERTY(EditDefaultsOnly, Category = "Vernalis|Player")
	float WalkSpeed = 320.f;

	UPROPERTY(EditDefaultsOnly, Category = "Vernalis|Player")
	float SprintSpeed = 600.f;

	UPROPERTY(EditDefaultsOnly, Category = "Vernalis|Player")
	float LookSensitivity = 0.4f;

private:
	void BuildInput();

	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void StartSprint();
	void StopSprint();
	void Interact();
	void ToggleHerbarium();
	void UpdateFocus();

	UPROPERTY()
	TObjectPtr<UInputMappingContext> Mapping;

	UPROPERTY()
	TObjectPtr<UInputAction> MoveAction;

	UPROPERTY()
	TObjectPtr<UInputAction> LookAction;

	UPROPERTY()
	TObjectPtr<UInputAction> JumpAction;

	UPROPERTY()
	TObjectPtr<UInputAction> SprintAction;

	UPROPERTY()
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY()
	TObjectPtr<UInputAction> HerbariumAction;

	TWeakObjectPtr<AVernalisPlant> FocusedPlant;
};
