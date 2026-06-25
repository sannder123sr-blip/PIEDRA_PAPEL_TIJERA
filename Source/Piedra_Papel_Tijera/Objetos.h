// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "Objetos.generated.h"

class UParticleSystem;
class UParticleSystemComponent; // NUEVO: Para guardar y apagar la partícula

UCLASS()
class PIEDRA_PAPEL_TIJERA_API AObjetos : public APawn
{
    GENERATED_BODY()

public:
    AObjetos();

protected:
    virtual void BeginPlay() override;

public:
    UPROPERTY(VisibleAnywhere, Category = "Componentes")
    USceneComponent* EscenaRaiz;

    UPROPERTY(VisibleAnywhere, Category = "Componentes")
    UStaticMeshComponent* MallaVisual;

    UPROPERTY(VisibleAnywhere, Category = "Efectos")
    UParticleSystem* ParticulaSpawn;

    UPROPERTY(VisibleAnywhere, Category = "Efectos")
    UParticleSystem* ParticulaDerrota;

    // NUEVO: Puntero para la partícula que está sonando/brillando
    UPROPERTY()
    UParticleSystemComponent* EfectoSpawnActivo;

    // NUEVO: Bandera para saber si es la mesa y evitar partículas
    bool bEsMesa;

    // NUEVO: Manejador del temporizador
    FTimerHandle TimerParticula;

    virtual void ReaccionarSeleccion();
    void ReproducirEfectoDerrota();

    // NUEVO: Función que apagará la partícula
    void ApagarParticulaSpawn();
};
