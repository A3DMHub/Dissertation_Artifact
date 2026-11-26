#include "Torch.h"
#include "Components/SceneComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SpotLightComponent.h"
#include "GameFramework/Character.h"
#include "Camera/CameraComponent.h"

ATorch::ATorch()
{
	PrimaryActorTick.bCanEverTick = false;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	TorchMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TorchMesh"));
	TorchMesh->SetupAttachment(Root);
	// Block visibility/camera traces so the player can trace and pick it up
	TorchMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	TorchMesh->SetCollisionResponseToAllChannels(ECR_Block);

	SpotLight = CreateDefaultSubobject<USpotLightComponent>(TEXT("SpotLight"));
	SpotLight->SetupAttachment(TorchMesh);
	SpotLight->SetIntensity(6000.f);
	SpotLight->SetAttenuationRadius(2000.f);
	SpotLight->SetInnerConeAngle(12.f);
	SpotLight->SetOuterConeAngle(32.f);
	SpotLight->SetVisibility(false);
}

void ATorch::BeginPlay()
{
	Super::BeginPlay();
	SetLightEnabled(bIsLightOn);
}

void ATorch::Interact_Implementation(APawn* InstigatorPawn)
{
	if (bIsPickedUp || !InstigatorPawn)
	{
		return;
	}

	bIsPickedUp = true;

	// Stop physics and collision so it doesn't push the player or fall to the ground
	TorchMesh->SetSimulatePhysics(false);
	TorchMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	USceneComponent* AttachTarget = InstigatorPawn->GetRootComponent();
	FName SocketToUse = NAME_None;

	if (ACharacter* Character = Cast<ACharacter>(InstigatorPawn))
	{
		if (USkeletalMeshComponent* MeshComp = Character->GetMesh())
		{
			if (!AttachSocketName.IsNone() && MeshComp->DoesSocketExist(AttachSocketName))
			{
				AttachTarget = MeshComp;
				SocketToUse = AttachSocketName;
			}
		}

		// Fallback to FirstPersonCameraComponent if present
		if (AttachTarget == InstigatorPawn->GetRootComponent())
		{
			if (UCameraComponent* Cam = Character->FindComponentByClass<UCameraComponent>())
			{
				AttachTarget = Cam;
			}
		}
	}

	AttachToComponent(AttachTarget, FAttachmentTransformRules::SnapToTargetNotIncludingScale, SocketToUse);

	// Turn light on upon pickup and notify UI listeners
	SetLightEnabled(true);
}

FText ATorch::GetInteractPrompt_Implementation() const
{
	return bIsPickedUp ? FText::GetEmpty() : PickupPrompt;
}

void ATorch::ToggleLight()
{
	if (!bIsPickedUp)
	{
		return;
	}
	SetLightEnabled(!bIsLightOn);
}

void ATorch::SetLightEnabled(bool bNewState)
{
	bIsLightOn = bNewState;
	if (SpotLight)
	{
		SpotLight->SetVisibility(bIsLightOn);
	}
	OnTorchStateChanged.Broadcast(bIsLightOn, bIsPickedUp);
}

