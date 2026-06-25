// Fill out your copyright notice in the Description page of Project Settings.

#include "Tijera.h"

ATijera::ATijera() {
static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/Modelos/Tijera/Meshy_AI_Arcane_Scissors_0624172520_texture.Meshy_AI_Arcane_Scissors_0624172520_texture'"));
if (MeshAsset.Succeeded()) { MallaVisual->SetStaticMesh(MeshAsset.Object); }
}

void ATijera::ReaccionarSeleccion()
{
    UE_LOG(LogTemp, Log, TEXT("Se ha materializado el objeto físico: Tijera 8<"));
}
