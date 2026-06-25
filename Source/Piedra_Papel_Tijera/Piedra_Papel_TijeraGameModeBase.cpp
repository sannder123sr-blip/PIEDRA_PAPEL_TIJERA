// Copyright Epic Games, Inc. All Rights Reserved.

#include "Piedra_Papel_TijeraGameModeBase.h"
#include "PPT_PlayerController.h"
#include "PPT_HUD.h"
#include "Piedra.h"
#include "Papel.h"
#include "Tijera.h"
#include "Mesa.h"
#include "Camera/CameraActor.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "Components/AudioComponent.h" 
#include "Sound/SoundBase.h"

APiedra_Papel_TijeraGameModeBase::APiedra_Papel_TijeraGameModeBase()
{
    PlayerControllerClass = APPT_PlayerController::StaticClass();
    HUDClass = APPT_HUD::StaticClass();
    DefaultPawnClass = nullptr;

    ClasePiedra = APiedra::StaticClass();
    ClasePapel = APapel::StaticClass();
    ClaseTijera = ATijera::StaticClass();
    ClaseMesa = AMesa::StaticClass();

    bJuegoIniciado = false;
    MensajeGanadorFinal = TEXT("");
    MensajeRonda = TEXT("");
    bTurnoP1 = false;
    bTurnoP2 = false;
    bEvaluando = false;

    static ConstructorHelpers::FObjectFinder<USoundBase> Audio1(TEXT("SoundWave'/Game/Musicaaaa/Music1.Music1'"));
    if (Audio1.Succeeded()) Musica1 = Audio1.Object;

    static ConstructorHelpers::FObjectFinder<USoundBase> Audio2(TEXT("SoundWave'/Game/Musicaaaa/Music2.Music2'"));
    if (Audio2.Succeeded()) Musica2 = Audio2.Object;

    static ConstructorHelpers::FObjectFinder<USoundBase> Audio3(TEXT("SoundWave'/Game/Musicaaaa/Music3.Music3'"));
    if (Audio3.Succeeded()) Musica3 = Audio3.Object;

    static ConstructorHelpers::FObjectFinder<USoundBase> Audio4(TEXT("SoundWave'/Game/Musicaaaa/Music4.Music4'"));
    if (Audio4.Succeeded()) Musica4 = Audio4.Object;
}

void APiedra_Papel_TijeraGameModeBase::BeginPlay()
{
    Super::BeginPlay();
    Arbitro = NewObject<UGameManager>(this);
    Arbitro->InicializarArbitro(EModoJuego::ModoCPU);
    ConfigurarEscenario();
}

void APiedra_Papel_TijeraGameModeBase::ConfigurarEscenario()
{
    UWorld* Mundo = GetWorld();
    if (!Mundo) return;

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    FRotator RotacionMesa = FRotator(0.0f, 90.0f, 0.0f);
    AObjetos* MesaActor = Mundo->SpawnActor<AObjetos>(ClaseMesa, FVector(0, 0, 0), RotacionMesa, SpawnParams);
    if (MesaActor) MesaActor->SetActorScale3D(FVector(7.0f, 7.0f, 7.0f));

    // Menú de muestra en la parte superior del tablero
    Mundo->SpawnActor<AObjetos>(ClasePiedra, FVector(150, 300, 240), FRotator::ZeroRotator, SpawnParams);
    Mundo->SpawnActor<AObjetos>(ClasePapel, FVector(150, 0, 240), FRotator::ZeroRotator, SpawnParams);
    Mundo->SpawnActor<AObjetos>(ClaseTijera, FVector(150, -300, 240), FRotator::ZeroRotator, SpawnParams);

    FVector PosicionCamara = FVector(-600.0f, 0.0f, 1700.0f);
    FRotator RotacionCamara = FRotator(-65.0f, 0.0f, 0.0f);
    ACameraActor* CamaraMesa = Mundo->SpawnActor<ACameraActor>(ACameraActor::StaticClass(), PosicionCamara, RotacionCamara, SpawnParams);

    APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
    if (PC && CamaraMesa)
    {
        PC->SetViewTarget(CamaraMesa);
        PC->bShowMouseCursor = true;
    }
}

void APiedra_Papel_TijeraGameModeBase::CambiarModoJuego(int32 Modo)
{
    if (Arbitro)
    {
        GetWorld()->GetTimerManager().ClearAllTimersForObject(this);

        EModoJuego NuevoModo = (Modo == 0) ? EModoJuego::ModoCPU : EModoJuego::Modo2Jugadores;
        Arbitro->InicializarArbitro(NuevoModo);

        bJuegoIniciado = true;
        MensajeGanadorFinal = TEXT("");
        MensajeRonda = TEXT("");
        Arbitro->ReiniciarMarcador();

        if (ObjetoLuchador1 && ObjetoLuchador1->IsValidLowLevel()) ObjetoLuchador1->Destroy();
        if (ObjetoLuchador2 && ObjetoLuchador2->IsValidLowLevel()) ObjetoLuchador2->Destroy();

        // NUEVO: Detener música anterior si estaba sonando
        if (MusicaFondoComponent && MusicaFondoComponent->IsPlaying())
        {
            MusicaFondoComponent->Stop();
        }

        // NUEVO: Lógica de 50% de probabilidad
        USoundBase* MusicaElegida = nullptr;
        if (NuevoModo == EModoJuego::ModoCPU) // Si elegimos CPU ('C')
        {
            // FMath::RandBool() devuelve True (50%) o False (50%)
            MusicaElegida = FMath::RandBool() ? Musica3 : Musica4;
        }
        else // Si elegimos PvP ('P')
        {
            MusicaElegida = FMath::RandBool() ? Musica1 : Musica2;
        }

        // NUEVO: Reproducir la música elegida
        if (MusicaElegida)
        {
            MusicaFondoComponent = UGameplayStatics::SpawnSound2D(this, MusicaElegida);
        }

        PrepararSiguienteRonda();
    }
}

void APiedra_Papel_TijeraGameModeBase::ProcesarInput(int32 IDJugador, short Eleccion)
{
    if (!Arbitro || !bJuegoIniciado || !MensajeGanadorFinal.IsEmpty() || bEvaluando) return;

    if (Arbitro->ModoActual == EModoJuego::ModoCPU)
    {
        if (IDJugador == 1 && bTurnoP1)
        {
            bTurnoP1 = false;
            // Limpieza extra por seguridad
            if (ObjetoLuchador1 && ObjetoLuchador1->IsValidLowLevel()) ObjetoLuchador1->Destroy();
            if (ObjetoLuchador2 && ObjetoLuchador2->IsValidLowLevel()) ObjetoLuchador2->Destroy();

            Arbitro->RegistrarJugada(1, Eleccion);
            SpawnLuchadores(Arbitro->GetOpcionP1(), Arbitro->GetOpcionP2());

            bEvaluando = true;
            GetWorld()->GetTimerManager().SetTimer(TimerResolucion, this, &APiedra_Papel_TijeraGameModeBase::EjecutarResolucionVisual, 3.0f, false);
        }
    }
    else
    {
        if (IDJugador == 1 && bTurnoP1)
        {
            bTurnoP1 = false;
            // Limpieza extra por seguridad
            if (ObjetoLuchador1 && ObjetoLuchador1->IsValidLowLevel()) ObjetoLuchador1->Destroy();
            if (ObjetoLuchador2 && ObjetoLuchador2->IsValidLowLevel()) ObjetoLuchador2->Destroy();

            Arbitro->RegistrarJugada(1, Eleccion);
            SpawnUnLuchador(1, Eleccion);

            GetWorld()->GetTimerManager().SetTimer(TimerOcultar, this, &APiedra_Papel_TijeraGameModeBase::OcultarEleccionP1, 4.0f, false);
            GetWorld()->GetTimerManager().SetTimer(TimerHabilitar, this, &APiedra_Papel_TijeraGameModeBase::HabilitarTurnoP2, 8.0f, false);
        }
        else if (IDJugador == 2 && bTurnoP2)
        {
            bTurnoP2 = false;
            Arbitro->RegistrarJugada(2, Eleccion);
            SpawnUnLuchador(2, Eleccion);

            if (ObjetoLuchador1 && ObjetoLuchador1->IsValidLowLevel()) ObjetoLuchador1->SetActorHiddenInGame(false);

            bEvaluando = true;
            GetWorld()->GetTimerManager().SetTimer(TimerResolucion, this, &APiedra_Papel_TijeraGameModeBase::EjecutarResolucionVisual, 3.0f, false);
        }
    }
}

void APiedra_Papel_TijeraGameModeBase::OcultarEleccionP1()
{
    if (ObjetoLuchador1 && ObjetoLuchador1->IsValidLowLevel())
    {
        ObjetoLuchador1->SetActorHiddenInGame(true);
    }
}

void APiedra_Papel_TijeraGameModeBase::HabilitarTurnoP2()
{
    bTurnoP2 = true;
}

void APiedra_Papel_TijeraGameModeBase::EjecutarResolucionVisual()
{
    if (Arbitro && Arbitro->EstanListos())
    {
        int32 ResultadoVisual = Arbitro->EjecutarDuelo();
        ResolverVisual(ResultadoVisual);

        if (ResultadoVisual == 1) MensajeRonda = TEXT("¡PUNTO PARA EL JUGADOR 1!");
        else if (ResultadoVisual == -1) MensajeRonda = TEXT("¡PUNTO PARA JUGADOR 2 / CPU!");
        else MensajeRonda = TEXT("¡EMPATE! NADIE SUMA PUNTOS");

        if (Arbitro->VictoriasP1 >= 2)
        {
            MensajeGanadorFinal = TEXT("¡JUGADOR 1 GANA LA PARTIDA!");
            // NUEVO: Detenemos la música
            if (MusicaFondoComponent) MusicaFondoComponent->Stop();
        }
        else if (Arbitro->VictoriasP2 >= 2)
        {
            MensajeGanadorFinal = TEXT("¡JUGADOR 2 / CPU GANA LA PARTIDA!");
            // NUEVO: Detenemos la música
            if (MusicaFondoComponent) MusicaFondoComponent->Stop();
        }
        else
        {
            GetWorld()->GetTimerManager().SetTimer(TimerSiguienteRonda, this, &APiedra_Papel_TijeraGameModeBase::PrepararSiguienteRonda, 2.0f, false);
        }
    }
}

void APiedra_Papel_TijeraGameModeBase::PrepararSiguienteRonda()
{
    // === SOLUCIÓN 1: LIMPIEZA DE TABLERO ===
    // Destruimos a los luchadores que quedaron vivos de la ronda anterior 
    // para que la mesa esté completamente vacía antes de elegir de nuevo.
    if (ObjetoLuchador1 && ObjetoLuchador1->IsValidLowLevel()) ObjetoLuchador1->Destroy();
    if (ObjetoLuchador2 && ObjetoLuchador2->IsValidLowLevel()) ObjetoLuchador2->Destroy();

    bTurnoP1 = true;
    bTurnoP2 = false;
    bEvaluando = false;
    MensajeRonda = TEXT("");
}

void APiedra_Papel_TijeraGameModeBase::SpawnUnLuchador(int32 Jugador, short Opcion)
{
    UWorld* Mundo = GetWorld();
    if (!Mundo) return;

    FActorSpawnParameters SpawnParams;
    SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    auto ObtenerClase = [&](short Op) -> TSubclassOf<AObjetos> {
        if (Op == 1) return ClasePiedra;
        if (Op == 2) return ClasePapel;
        return ClaseTijera;
        };

    // === SOLUCIÓN 2: INVERSIÓN DE POSICIONES ===
    // Jugador 1 (-250) a la Izquierda. Jugador 2 (250) a la Derecha.
    if (Jugador == 1)
        ObjetoLuchador1 = Mundo->SpawnActor<AObjetos>(ObtenerClase(Opcion), FVector(-150, -250, 260), FRotator::ZeroRotator, SpawnParams);
    else
        ObjetoLuchador2 = Mundo->SpawnActor<AObjetos>(ObtenerClase(Opcion), FVector(-150, 250, 260), FRotator::ZeroRotator, SpawnParams);
}

void APiedra_Papel_TijeraGameModeBase::SpawnLuchadores(short Opcion1, short Opcion2)
{
    SpawnUnLuchador(1, Opcion1);
    SpawnUnLuchador(2, Opcion2);
}

void APiedra_Papel_TijeraGameModeBase::ResolverVisual(int32 ResultadoVisual)
{
    if (ResultadoVisual == 1 && ObjetoLuchador2) ObjetoLuchador2->ReproducirEfectoDerrota();
    else if (ResultadoVisual == -1 && ObjetoLuchador1) ObjetoLuchador1->ReproducirEfectoDerrota();
    else
    {
        if (ObjetoLuchador1) ObjetoLuchador1->ReproducirEfectoDerrota();
        if (ObjetoLuchador2) ObjetoLuchador2->ReproducirEfectoDerrota();
    }
}