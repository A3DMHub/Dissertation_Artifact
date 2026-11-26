#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Interactable.h"
#include "Torch.generated.h"

class USceneComponent;
class UStaticMeshComponent;
class USpotLightComponent;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnTorchStateChanged, bool, bIsLightOn, bool, bHasTorch);

UCLASS()
class DISSERTATION_HORROR_API ATorch : public AActor, public IInteractable
{
	GENERATED_BODY()

public:
	ATorch();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Torch|Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Torch|Components")
	TObjectPtr<UStaticMeshComponent> TorchMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Torch|Components")
	TObjectPtr<USpotLightComponent> SpotLight;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Torch|UI")
	FText PickupPrompt = FText::FromString(TEXT("[E] Pick up Torch"));

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Torch|Attachment")
	FName AttachSocketName = NAME_None;

	UPROPERTY(BlueprintReadOnly, Category = "Torch|State")
	bool bIsPickedUp = false;

	UPROPERTY(BlueprintReadOnly, Category = "Torch|State")
	bool bIsLightOn = false;

	UPROPERTY(BlueprintAssignable, Category = "Torch|Events")
	FOnTorchStateChanged OnTorchStateChanged;

	UFUNCTION(BlueprintCallable, Category = "Torch|Actions")
	void ToggleLight();

	UFUNCTION(BlueprintCallable, Category = "Torch|Actions")
	void SetLightEnabled(bool bNewState);

	virtual void Interact_Implementation(APawn* InstigatorPawn) override;
	virtual FText GetInteractPrompt_Implementation() const override;

protected:
	virtual void BeginPlay() override;
};
