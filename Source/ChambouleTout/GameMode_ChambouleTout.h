#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameMode.h"
#include "Kismet/GameplayStatics.h"
#include "GameMode_ChambouleTout.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnScoreChanged, int32, NewScore);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnEndGame, int32, EndScore);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnProjectileCountChanged, int32, NewProjectiles);


/**
 * @brief Classe de mode de jeu pour gérer les états du jeu et suivre les scores dans le jeu ChambouleTout.
 * Gère la logique au niveau du jeu telle que le score et la gestion des niveaux.
 */
UCLASS()
class CHAMBOULETOUT_API AGameMode_ChambouleTout : public AGameMode
{
	GENERATED_BODY()

private:
	// @brief Compteur global pour toutes les collisions (Score)
	int32 TotalCollisionCount;
	void CallOnEndGame();

protected:
	virtual void InitGame(const FString& MapName, const FString& Options, FString& ErrorMessage) override;

// Declaration des methodes public
public:
	AGameMode_ChambouleTout();

	UPROPERTY(BlueprintAssignable)
	FOnScoreChanged OnScoreChanged;

	UPROPERTY(BlueprintAssignable)
	FOnEndGame OnEndGame;

	UPROPERTY(BlueprintAssignable)
	FOnProjectileCountChanged OnProjectileCountChanged;

	void NotifyProjectilesCount(int32 ProjectileCount);

	// @brief Recharge le niveau en cours
	// @param Precisez le contexte du niveau (this)
	void ReloadLevel();

	// @brief Augmente le score general de 1
	void IncreaseScore();

	// @brief Affiche le score a l'ecran
	void LogScore();

	int32 GetTotalCollisionCount() const;
};