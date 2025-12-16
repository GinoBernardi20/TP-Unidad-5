#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// --- 1. Definición de Estructuras y Variables Globales ---

// Estructura para representar la Pelota
struct Ball {
    Vector2 position;
    Vector2 speed; // Velocidad de movimiento en X y Y (píxeles por frame)
    float radius;
    Texture2D texture; // ¡Nuevo! Textura/Sprite de la pelota
    Color color; // Aún útil para tintar el sprite
};

// Enum para gestionar los estados del juego
enum GameState {
    MENU,
    PLAYING
};

// Parámetros del Juego y Globales
const int screenWidth = 800;
const int screenHeight = 600;
const float MAX_SPEED_MAGNITUDE = 10.0f; // Límite superior para la velocidad total
const float MIN_SPEED_MAGNITUDE = 2.0f;  // Límite inferior
const float SPEED_STEP = 0.5f;           // Incremento/decremento de velocidad al pulsar teclas

Ball ball;
GameState currentState = MENU;
float gameSpeedFactor = 1.0f; // Factor global de velocidad, 1.0 es normal.
Texture2D ballTexture; // Textura global para la pelota

// --- Funciones Auxiliares de Inicialización ---

// Función para inicializar la pelota con posición y velocidad aleatoria
void InitBall() {
    ball.radius = 32.0f; // Ajustado para un sprite común (ej: 64x64)
    ball.position.x = screenWidth / 2.0f;
    ball.position.y = screenHeight / 2.0f;
    ball.color = WHITE; // Sprite se dibujará sin tintado por defecto

    // Inicializar velocidad aleatoria (magnitud entre 4 y 6)
    float magnitude = (float)GetRandomValue(40, 60) / 10.0f;
    float angle = (float)GetRandomValue(0, 360) * DEG2RAD;

    ball.speed.x = magnitude * cosf(angle);
    ball.speed.y = magnitude * sinf(angle);
}


void LoadResources() {
    
    ballTexture = LoadTexture("resources/ball.png");
    ball.texture = ballTexture;

    
    if (ballTexture.id == 0) {
        printf("¡ADVERTENCIA! No se pudo cargar 'ball.png'. La pelota no se dibujará.\n");
        // Puedes asignar una textura de respaldo o simplemente dejarla sin dibujar el sprite.
    }
}

// Descarga de recursos al cerrar
void UnloadResources() {
    UnloadTexture(ballTexture);
}

// --- 2. Funciones de Lógica del Juego (Update) ---

// Implementación de la función personalizada UpdateBall()
void UpdateBall() {
    // 1. Mover la pelota, aplicando el factor de velocidad global
    ball.position.x += ball.speed.x * gameSpeedFactor;
    ball.position.y += ball.speed.y * gameSpeedFactor;

    // 2. Comprobar colisiones con los bordes (Rebote)
    bool collided = false;

    // Rebote horizontal
    if ((ball.position.x + ball.radius) >= screenWidth) {
        ball.position.x = screenWidth - ball.radius;
        ball.speed.x *= -1;
        collided = true;
    }
    else if ((ball.position.x - ball.radius) <= 0) {
        ball.position.x = ball.radius;
        ball.speed.x *= -1;
        collided = true;
    }

    // Rebote vertical
    if ((ball.position.y + ball.radius) >= screenHeight) {
        ball.position.y = screenHeight - ball.radius;
        ball.speed.y *= -1;
        collided = true;
    }
    else if ((ball.position.y - ball.radius) <= 0) {
        ball.position.y = ball.radius;
        ball.speed.y *= -1;
        collided = true;
    }

    // 3. Dirección aleatoria al colisionar y control de velocidad
    if (collided) {
        // Pequeña perturbación aleatoria para evitar bucles de rebote perfectos
        float perturbX = (float)GetRandomValue(-15, 15) / 100.0f; // Entre -0.15 y 0.15
        float perturbY = (float)GetRandomValue(-15, 15) / 100.0f;

        ball.speed.x += perturbX;
        ball.speed.y += perturbY;

        // Normalizar la velocidad para que la magnitud se mantenga dentro de los límites
        float currentMagnitude = sqrtf(ball.speed.x * ball.speed.x + ball.speed.y * ball.speed.y);

        if (currentMagnitude > MAX_SPEED_MAGNITUDE) {
            // Escalar hacia abajo
            float factor = MAX_SPEED_MAGNITUDE / currentMagnitude;
            ball.speed.x *= factor;
            ball.speed.y *= factor;
        }
        else if (currentMagnitude < MIN_SPEED_MAGNITUDE) {
            // Escalar hacia arriba
            float factor = MIN_SPEED_MAGNITUDE / currentMagnitude;
            ball.speed.x *= factor;
            ball.speed.y *= factor;
        }
    }
}

// Función de manejo de entrada
void HandleInput() {
    // Control de estado (Menú a Jugar)
    if (IsKeyPressed(KEY_ENTER)) {
        if (currentState == MENU) {
            currentState = PLAYING;
            printf("¡Juego iniciado!\n");
        }
    }

    // Control de velocidad (solo en estado PLAYING)
    if (currentState == PLAYING) {
        if (IsKeyPressed(KEY_UP)) {
            gameSpeedFactor += SPEED_STEP;
            if (gameSpeedFactor > 3.0f) gameSpeedFactor = 3.0f; // Límite de velocidad
            printf("Velocidad aumentada a: %.1fx\n", gameSpeedFactor);
        }
        if (IsKeyPressed(KEY_DOWN)) {
            gameSpeedFactor -= SPEED_STEP;
            if (gameSpeedFactor < 0.1f) gameSpeedFactor = 0.1f; // Límite de velocidad
            printf("Velocidad disminuida a: %.1fx\n", gameSpeedFactor);
        }
    }
}

// Función principal de Actualización del Juego (Lógica)
void UpdateGame() {
    HandleInput();

    if (currentState == PLAYING) {
        UpdateBall();
    }
}

// --- 3. Funciones de Dibujo (Draw) ---

// Función de Dibujo del Juego
void DrawGame() {
    BeginDrawing();
    ClearBackground(DARKGRAY);

    if (currentState == MENU) {
        DrawText("PULSE ENTER PARA JUGAR", 180, 200, 30, RAYWHITE);
        DrawText("Use ARRIBA/ABAJO para controlar la velocidad", 150, 250, 20, LIGHTGRAY);
        DrawText("", 250, 300, 20, LIGHTGRAY);
    }
    else if (currentState == PLAYING) {
        // Dibujar el Sprite de la pelota
        // La posición debe ser ajustada para dibujar desde el centro,
        // (ball.position.x - ball.radius) es la esquina superior izquierda
        if (ball.texture.id != 0) {
            DrawTextureEx(
                ball.texture,
                Vector2{ ball.position.x - ball.radius, ball.position.y - ball.radius },
                0.0f,
                (ball.radius * 2) / ball.texture.width,
                ball.color
            );
        }
        else {
            // Dibujar un círculo de respaldo si no hay textura
            DrawCircleV(ball.position, ball.radius, RED);
        }

        // Mostrar información de depuración
        DrawText(TextFormat("Pos: (%.0f, %.0f)", ball.position.x, ball.position.y), 10, 10, 20, LIGHTGRAY);
        DrawText(TextFormat("Vel: (%.1f, %.1f)", ball.speed.x, ball.speed.y), 10, 35, 20, LIGHTGRAY);
        DrawText(TextFormat("Factor Velocidad: %.1fx", gameSpeedFactor), 10, 60, 20, YELLOW);
    }

    EndDrawing();
}

// --- 4. Función Principal ---

int main(void) {
    // Inicialización
    InitWindow(screenWidth, screenHeight, "TP UNIDAD 5 - Pelotita Rebotante");
    srand(time(NULL));
    SetTargetFPS(60);

    // Cargar recursos e Inicializar variables del juego
    LoadResources();
    InitBall();

    // Bucle principal del juego
    while (!WindowShouldClose()) {
        // Lógica de actualización y manejo de entrada
        UpdateGame();

        // Dibujo
        DrawGame();
    }

    // Desinicialización y Cierre
    UnloadResources();
    CloseWindow();

    return 0;
}