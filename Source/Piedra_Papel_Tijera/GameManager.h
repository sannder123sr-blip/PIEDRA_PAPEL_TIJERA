// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Jugador.h"
#include "GameManager.generated.h"

UCLASS()
class PIEDRA_PAPEL_TIJERA_API UGameManager : public UObject
{
    GENERATED_BODY()

public:
    UGameManager();

    void InicializarArbitro(EModoJuego NuevoModo);
    void RegistrarJugada(int32 IDJugador, short Eleccion);
    bool EstanListos();
    int32 EjecutarDuelo();

    int32 VictoriasP1;
    int32 VictoriasP2;
    void ReiniciarMarcador();

    // NUEVO: Para saber qué spawnear visualmente
    short GetOpcionP1();
    short GetOpcionP2();

    EModoJuego ModoActual;

private:
    UPROPERTY()
    UJugador* Jugador1;

    UPROPERTY()
    UJugador* Jugador2;

    bool bJugador1Listo;
    bool bJugador2Listo;
};