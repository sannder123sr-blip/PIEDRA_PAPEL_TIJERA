// Fill out your copyright notice in the Description page of Project Settings.

#include "Objetos.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystem.h"
#include "Particles/ParticleSystemComponent.h"
#include "TimerManager.h" // NUEVO: Necesario para contar los 2 segundos

AObjetos::AObjetos()
{
    PrimaryActorTick.bCanEverTick = false;
    bEsMesa = false; // Por defecto, son objetos de juego

    EscenaRaiz = CreateDefaultSubobject<USceneComponent>(TEXT("EscenaRaiz"));
    RootComponent = EscenaRaiz;

    MallaVisual = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MallaVisual"));
    MallaVisual->SetupAttachment(RootComponent);

    static ConstructorHelpers::FObjectFinder<UParticleSystem> AssetSpawn(TEXT("ParticleSystem'/Game/AuraFX01/Particles/P_ky_aura09.P_ky_aura09'"));
    if (AssetSpawn.Succeeded()) { ParticulaSpawn = AssetSpawn.Object; }

    static ConstructorHelpers::FObjectFinder<UParticleSystem> AssetDerrota(TEXT("ParticleSystem'/Game/AuraFX01/Particles/P_ky_aura26.P_ky_aura26'"));
    if (AssetDerrota.Succeeded()) { ParticulaDerrota = AssetDerrota.Object; }
}

void AObjetos::BeginPlay()
{
    Super::BeginPlay();

    // NUEVO: Solo instanciamos partículas si NO es la mesa
    if (!bEsMesa && ParticulaSpawn)
    {
        // Guardamos la referencia de la partícula que acabamos de crear
        EfectoSpawnActivo = UGameplayStatics::SpawnEmitterAttached(ParticulaSpawn, MallaVisual);

        // Iniciamos un conteo exacto de 2.0 segundos para llamar a la función ApagarParticulaSpawn
        GetWorldTimerManager().SetTimer(TimerParticula, this, &AObjetos::ApagarParticulaSpawn, 2.0f, false);
    }
}

void AObjetos::ApagarParticulaSpawn()
{
    // A los 2 segundos, si la partícula sigue viva, la destruimos
    if (EfectoSpawnActivo)
    {
        EfectoSpawnActivo->DestroyComponent();
    }
}

void AObjetos::ReaccionarSeleccion() {}

void AObjetos::ReproducirEfectoDerrota()
{
    if (ParticulaDerrota)
    {
        // SOLUCIÓN: Usar Attached hace que la partícula sea "hija" del objeto. 
        // Cuando el objeto muere en 1 segundo, el motor apagará el fuego automáticamente.
        UGameplayStatics::SpawnEmitterAttached(ParticulaDerrota, RootComponent);
    }
    MallaVisual->SetVisibility(false);

    // El objeto y su fuego desaparecen de la memoria en 1 segundo exacto.
    SetLifeSpan(1.0f);
}

