#pragma once
#include "raylib.h"

class Beyblade
{
private:
    Vector2 posicion;
    Vector2 direccion;
    float velocidad;

    //para que el beyblade "gire"
    float angulo;
    float velocidadAngular;

    float radio;
    Texture2D textura;

public:
    // Constructor
    Beyblade(Vector2 posInicial, Vector2 dirInicial, float velInicial, float radio, const char* pathTextura);

    ~Beyblade();

    void Update(float deltaTime, int screenWidth, int screenHeight);

    void Draw() const;

    void ControlVelocidad();

    Vector2 GetPosicion() const;
    float GetRadio() const;

    void SetVelocidad(float nuevaVel);
    float GetVelocidad() const;

    void AumentarVelocidad(float cantidad);
    void DisminuirVelocidad(float cantidad);
};
