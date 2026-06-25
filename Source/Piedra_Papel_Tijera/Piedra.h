// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Objetos.h"
#include "Piedra.generated.h"

UCLASS()
class PIEDRA_PAPEL_TIJERA_API APiedra : public AObjetos
{
    GENERATED_BODY()
public:
    APiedra();
    virtual void ReaccionarSeleccion() override;
};
