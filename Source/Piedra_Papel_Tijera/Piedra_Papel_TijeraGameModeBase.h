// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameManager.h"
#include "Objetos.h"
#include "Piedra_Papel_TijeraGameModeBase.generated.h"

class USoundBase;
class UAudioComponent;

UCLASS()
class PIEDRA_PAPEL_TIJERA_API APiedra_Papel_TijeraGameModeBase : public AGameModeBase
{
    GENERATED_BODY()

public:
    APiedra_Papel_TijeraGameModeBase();

    void ProcesarInput(int32 IDJugador, short Eleccion);
    void CambiarModoJuego(int32 Modo);

    bool bJuegoIniciado;
    FString MensajeGanadorFinal;
    FString MensajeRonda;

    UGameManager* GetArbitro() { return Arbitro; }

    // NUEVO: Variables para controlar quién puede jugar
    bool bTurnoP1;
    bool bTurnoP2;
    bool bEvaluando;

protected:
    virtual void BeginPlay() override;

private:
    UPROPERTY()
    UGameManager* Arbitro;

    TSubclassOf<class AObjetos> ClasePiedra;
    TSubclassOf<class AObjetos> ClasePapel;
    TSubclassOf<class AObjetos> ClaseTijera;
    TSubclassOf<class AObjetos> ClaseMesa;

    AObjetos* ObjetoLuchador1;
    AObjetos* ObjetoLuchador2;

    // NUEVO: Controladores de tiempo
    FTimerHandle TimerOcultar;
    FTimerHandle TimerHabilitar;
    FTimerHandle TimerResolucion;
    FTimerHandle TimerSiguienteRonda;

    void ConfigurarEscenario();
    void SpawnUnLuchador(int32 Jugador, short Opcion);
    void SpawnLuchadores(short Opcion1, short Opcion2);
    void ResolverVisual(int32 ResultadoVisual);

    // NUEVO: Funciones que llamarán los temporizadores
    void OcultarEleccionP1();
    void HabilitarTurnoP2();
    void EjecutarResolucionVisual();
    void PrepararSiguienteRonda();

    USoundBase* Musica1;
    USoundBase* Musica2;
    USoundBase* Musica3;
    USoundBase* Musica4;
    UAudioComponent* MusicaFondoComponent;
};
