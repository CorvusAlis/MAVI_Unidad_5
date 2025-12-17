#include "Beyblade.h"
#include <cmath>

Beyblade::Beyblade(Vector2 posInicial, Vector2 dirInicial, float velInicial, float radio, const char* pathTextura)
    : posicion(posInicial),
    velocidad(velInicial),
    radio(radio),
    angulo(0.0f),
    velocidadAngular(360.0) //1 giro por segundo
{
    textura = LoadTexture(pathTextura);

    //normalizacion de velocidad para que se mueva de forma consistente
    float length = sqrtf(dirInicial.x * dirInicial.x + dirInicial.y * dirInicial.y);
    direccion = { dirInicial.x / length, dirInicial.y / length };
}

Beyblade::~Beyblade()
{
    UnloadTexture(textura);
}

void Beyblade::Update(float deltaTime, int screenWidth, int screenHeight)
{
    //movimiento consistente con framerate
    posicion.x += direccion.x * velocidad * deltaTime;
    posicion.y += direccion.y * velocidad * deltaTime;

    //control del giro
    velocidadAngular = velocidad * 2.0f;    //entre mas rapido se mueva, mas rapido gira
    angulo += velocidadAngular * deltaTime;

    if (angulo >= 360.0f)
        angulo -= 360.0f;

    //rebota en los bordes de la pantalla segun el tamaño de la misma

    //horizontal
    if (posicion.x - radio <= 0)
    {
        posicion.x = radio;
        direccion.x *= -1;
    }
    else if (posicion.x + radio >= screenWidth)
    {
        posicion.x = screenWidth - radio;
        direccion.x *= -1;
    }

    //vertical
    if (posicion.y - radio <= 0)
    {
        posicion.y = radio;
        direccion.y *= -1;
    }
    else if (posicion.y + radio >= screenHeight)
    {
        posicion.y = screenHeight - radio;
        direccion.y *= -1;
    }
}

void Beyblade::Draw() const
{
    //se usan rectangulos origen y destino como parametros para usar luego con DrawTexturePro
    Rectangle source = {
        0, 0,
        (float)textura.width,
        (float)textura.height
    };

    Rectangle dest = {
        posicion.x,
        posicion.y,
        radio * 2,
        radio * 2
    };

    Vector2 origen = { radio, radio };

    DrawTexturePro(textura, source, dest, origen, angulo, WHITE);
}

void Beyblade::ControlVelocidad()
{
    const float aumento = 50.0f;

    if (IsKeyPressed(KEY_UP))
    {
        AumentarVelocidad(aumento);
    }

    if (IsKeyPressed(KEY_DOWN))
    {
        DisminuirVelocidad(aumento);
    }
}

void Beyblade::SetVelocidad(float nuevaVel)
{
    velocidad = (nuevaVel < 0) ? 0 : nuevaVel;
}

void Beyblade::AumentarVelocidad(float cantidad)
{
    velocidad += cantidad;
}

void Beyblade::DisminuirVelocidad(float cantidad)
{
    velocidad -= cantidad;
    if (velocidad < 0) velocidad = 0;
}

Vector2 Beyblade::GetPosicion() const
{
    return posicion;
}

float Beyblade::GetRadio() const
{
    return radio;
}


float Beyblade::GetVelocidad() const
{
    return velocidad;
}