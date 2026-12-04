#include "Player/VernalisCharacter.h"

#include "Player/VernalisHerbariumSubsystem.h"
#include "Player/VernalisPlayerController.h"
#include "Plants/VernalisPlant.h"

#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Engine/GameInstance.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"

AVernalisCharacter::AVernalisCharacter()
{
	PrimaryActorTick.bCanEverTick = true;

	GetCapsuleComponent()->InitCapsuleSize(34.f, 90.f);

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(GetCapsuleComponent());
	Camera->SetRelativeLocation(FVector(0.f, 0.f, 68.f));
	Camera->bUsePawnControlRotation = true;
	Camera->SetFieldOfView(80.f);

	bUseControllerRotationYaw = true;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->BrakingDecelerationWalking = 1400.f;
}

void AVernalisCharacter::Tick(const float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UpdateFocus();
}

// ---------------------------------------------------------------- input

void AVernalisCharacter::BuildInput()
{
	auto MakeAction = [this](const TCHAR* Name, const EInputActionValueType Type)
	{
		UInputAction* Action = NewObject<UInputAction>(this, Name);
		Action->ValueType = Type;
		return Action;
	};

	MoveAction = MakeAction(TEXT("IA_Move"), EInputActionValueType::Axis2D);
	LookAction = MakeAction(TEXT("IA_Look"), EInputActionValueType::Axis2D);
	JumpAction = MakeAction(TEXT("IA_Jump"), EInputActionValueType::Boolean);
	SprintAction = MakeAction(TEXT("IA_Sprint"), EInputActionValueType::Boolean);
	InteractAction = MakeAction(TEXT("IA_Interact"), EInputActionValueType::Boolean);
	HerbariumAction = MakeAction(TEXT("IA_Herbarium"), EInputActionValueType::Boolean);

	Mapping = NewObject<UInputMappingContext>(this, TEXT("IMC_Vernalis"));

	// WASD into a 2D vector: W/S drive Y (swizzled), A/D drive X.
	auto Negate = [this]()
	{
		return NewObject<UInputModifierNegate>(this);
	};
	auto ToY = [this]()
	{
		UInputModifierSwizzleAxis* Swizzle = NewObject<UInputModifierSwizzleAxis>(this);
		Swizzle->Order = EInputAxisSwizzle::YXZ;
		return Swizzle;
	};

	Mapping->MapKey(MoveAction, EKeys::W).Modifiers.Add(ToY());
	{
		FEnhancedActionKeyMapping& S = Mapping->MapKey(MoveAction, EKeys::S);
		S.Modifiers.Add(ToY());
		S.Modifiers.Add(Negate());
	}
	Mapping->MapKey(MoveAction, EKeys::A).Modifiers.Add(Negate());
	Mapping->MapKey(MoveAction, EKeys::D);

	{
		UInputModifierNegate* InvertY = NewObject<UInputModifierNegate>(this);
		InvertY->bX = false;
		InvertY->bY = true;
		InvertY->bZ = false;
		Mapping->MapKey(LookAction, EKeys::Mouse2D).Modifiers.Add(InvertY);
	}

	Mapping->MapKey(JumpAction, EKeys::SpaceBar);
	Mapping->MapKey(SprintAction, EKeys::LeftShift);
	Mapping->MapKey(InteractAction, EKeys::E);
	Mapping->MapKey(HerbariumAction, EKeys::Tab);
}

void AVernalisCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	BuildInput();

	if (const APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* InputSubsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			InputSubsystem->ClearAllMappings();
			InputSubsystem->AddMappingContext(Mapping, 0);
		}
	}

	UEnhancedInputComponent* Input = CastChecked<UEnhancedInputComponent>(PlayerInputComponent);
	Input->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AVernalisCharacter::Move);
	Input->BindAction(LookAction, ETriggerEvent::Triggered, this, &AVernalisCharacter::Look);
	Input->BindAction(JumpAction, ETriggerEvent::Started, this, &ACharacter::Jump);
	Input->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
	Input->BindAction(SprintAction, ETriggerEvent::Started, this, &AVernalisCharacter::StartSprint);
	Input->BindAction(SprintAction, ETriggerEvent::Completed, this, &AVernalisCharacter::StopSprint);
	Input->BindAction(InteractAction, ETriggerEvent::Started, this, &AVernalisCharacter::Interact);
	Input->BindAction(HerbariumAction, ETriggerEvent::Started, this, &AVernalisCharacter::ToggleHerbarium);
}

void AVernalisCharacter::Move(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	AddMovementInput(GetActorForwardVector(), Axis.Y);
	AddMovementInput(GetActorRightVector(), Axis.X);
}

void AVernalisCharacter::Look(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();
	AddControllerYawInput(Axis.X * LookSensitivity);
	AddControllerPitchInput(Axis.Y * LookSensitivity);
}

void AVernalisCharacter::StartSprint()
{
	GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
}

void AVernalisCharacter::StopSprint()
{
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

// ---------------------------------------------------------------- plants

AVernalisPlant* AVernalisCharacter::GetFocusedPlant() const
{
	return FocusedPlant.Get();
}


void AVernalisCharacter::UpdateFocus()
{
	FocusedPlant.Reset();

	const FVector Start = Camera->GetComponentLocation();
	const FVector End = Start + Camera->GetForwardVector() * InteractRange;

	FCollisionQueryParams Params(SCENE_QUERY_STAT(VernalisFocus), false, this);
	FHitResult Hit;
	// A small sphere makes low plants easy to target.
	if (GetWorld()->SweepSingleByChannel(Hit, Start, End, FQuat::Identity, ECC_Visibility,
		FCollisionShape::MakeSphere(18.f), Params))
	{
		FocusedPlant = Cast<AVernalisPlant>(Hit.GetActor());
	}
}

void AVernalisCharacter::Interact()
{
	AVernalisPlant* Plant = FocusedPlant.Get();
	if (!Plant)
	{
		return;
	}

	if (Plant->IsDormant())
	{
		Plant->Wake();
		if (UGameInstance* GI = GetGameInstance())
		{
			if (UVernalisHerbariumSubsystem* Herbarium = GI->GetSubsystem<UVernalisHerbariumSubsystem>())
			{
				Herbarium->RecordSpecies(Plant->GetSpecies());
			}
		}
	}
	else
	{
		// Prototype stand-in for watering / tending: grow one stage.
		Plant->AdvanceStage();
	}
}

void AVernalisCharacter::ToggleHerbarium()
{
	if (AVernalisPlayerController* PC = Cast<AVernalisPlayerController>(GetController()))
	{
		PC->ToggleHerbarium();
	}
}
