// Fill out your copyright notice in the Description page of Project Settings.


#include "PawnLauncher.h"
#include "Projectile.h"
#include "GameMode_ChambouleTout.h"

void APawnLauncher::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	// Appel de la fonction parent de SetupPlayerInputComponent
	Super::SetupPlayerInputComponent(PlayerInputComponent);


	if (InputData)
	{
		if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PlayerInputComponent))
		{
			Input->BindAction(InputData->SpawnProjectileAction, ETriggerEvent::Started, this, &APawnLauncher::SpawnProjectile);
		}
	}
}

void APawnLauncher::BeginPlay()
{
	// Appel de la fonction parent de BeginPlay
	Super::BeginPlay();

	if (InputData)
	{
		if (APlayerController* PC = Cast<APlayerController>(GetController()))
		{
			if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem< UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
			{
				Subsystem->AddMappingContext(InputData->DefaultMappingContext, 0);
			}
		}
	}

	// Affichage du nombre de projectile
	LogProjectiles();

	if (AGameMode_ChambouleTout* GM = Cast<AGameMode_ChambouleTout>(UGameplayStatics::GetGameMode(this)))
	{
		GM->NotifyProjectilesCount(RemainingProjectiles);
	}
}

void APawnLauncher::SpawnProjectile()
{
	// Verification du nombre de projectile restant
	if (ProjectileCanSpawn())
	{
		// Initialisation de la position et de l'orientation du projectile
		FVector Location = GetActorLocation();
		FRotator Rotation = GetControlRotation();

		// Instantiation de l'actor
		AProjectile* Projectile = GetWorld()->SpawnActor<AProjectile>(ProjectileBlueprint, Location, Rotation);
		
		// Decompte d'un projectile
		DecreaseRemainingProjectiles();
	}
}

void APawnLauncher::LogProjectiles()
{
	// Affichage du nombre de projectile dans le log
	UE_LOG(LogTemp, Log, TEXT("Spawn Projectile, remain : %d"), RemainingProjectiles);

	// Affichage du nombre de projectile sur l'ecran
	//FString Message = FString::Printf(TEXT("Projectile : %d"), RemainingProjectiles);
	//GEngine->AddOnScreenDebugMessage(1, 100.0f, FColor::Black, Message);

}

void APawnLauncher::DecreaseRemainingProjectiles()
{
	RemainingProjectiles--;

	if (AGameMode_ChambouleTout* GM = Cast<AGameMode_ChambouleTout>(UGameplayStatics::GetGameMode(this)))
	{
		GM->NotifyProjectilesCount(RemainingProjectiles);
	}

	LogProjectiles();
}

bool APawnLauncher::ProjectileCanSpawn()
{
	return RemainingProjectiles > 0;
}

