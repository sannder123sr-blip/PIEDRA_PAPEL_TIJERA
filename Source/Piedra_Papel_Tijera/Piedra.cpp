// Fill out your copyright notice in the Description page of Project Settings.

#include "Piedra.h"

APiedra::APiedra()
{
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/Modelos/Piedra/Meshy_AI_Azure_Ice_Prism_0624155520_texture.Meshy_AI_Azure_Ice_Prism_0624155520_texture'"));
    if(MeshAsset.Succeeded()) { MallaVisual->SetStaticMesh(MeshAsset.Object); }
}

void APiedra::ReaccionarSeleccion()
{
    UE_LOG(LogTemp, Log, TEXT("Se ha materializado el objeto físico: Piedra ()"));
}