// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "Jugador.generated.h"

UENUM(BlueprintType)
enum class EModoJuego : uint8
{
    ModoCPU = 0,
    Modo2Jugadores = 1
};

UCLASS()
class PIEDRA_PAPEL_TIJERA_API UJugador : public UObject
{
    GENERATED_BODY()

private:
    // Atributos Privados (Encapsulamiento)
    short opcionJugada;
    int32 puntaje;

    // Método Privado de comparación
    int32 evaluar(UJugador* contrario);

public:
    // Atributo Público
    FString nombre;

    // Constructor por defecto
    UJugador();

    // Métodos Públicos
    void Inicializar(FString InNombre, int32 PuntajeInicial = 0);
    void seleccionar(short eleccion);
    FString traducir();
    void jugar(UJugador* contrario);
    float obtenerEficiencia(int32 nroPartidas);

    // Getters auxiliares para el flujo externo
    short GetOpcionJugada() const { return opcionJugada; }
};
