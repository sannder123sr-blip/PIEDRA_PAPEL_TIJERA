// Fill out your copyright notice in the Description page of Project Settings.

#include "Papel.h"

APapel::APapel() {
    static ConstructorHelpers::FObjectFinder<UStaticMesh> MeshAsset(TEXT("StaticMesh'/Game/Modelos/Papel/Meshy_AI_Ancient_Parchment_Map_0624171643_texture.Meshy_AI_Ancient_Parchment_Map_0624171643_texture'"));
    if (MeshAsset.Succeeded()) { MallaVisual->SetStaticMesh(MeshAsset.Object); }
}

void APapel::ReaccionarSeleccion() 
{
    UE_LOG(LogTemp, Log, TEXT("Se ha materializado el objeto físico: Papel []"));
}
