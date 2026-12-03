#include <iostream>
#ifndef NDEBUG
#endif

#include "raylib.h"

int main(void)
{
	InitWindow(1000, 800, "Trabajo Practico Integrador de Luciano");
	SetTargetFPS(60);

	// carga de recursos
	Texture2D fondo = LoadTexture("sprites/fondo.png");
	Texture2D personaje = LoadTexture("sprites/sprite1.png");
	Texture2D personajeSalto = LoadTexture("sprites/sprite2.png");
	Texture2D plataforma = LoadTexture("sprites/plataforma.png");
	Texture2D fireball = LoadTexture("sprites/fireball.png");
	Texture2D bandera = LoadTexture("sprites/bandera.png");

	InitAudioDevice();
	Sound salto = LoadSound("sounds/salto.mp3");

	// definicion de estructuras y variables
	Vector2 plataformas[6] = {
		{ 10, 700 },
		{ 300, 700 },
		{ 590, 620 },
		{ 820, 540 },
		{ 400, 450 },
		{ 100, 390 }
	};

	struct Fireball
	{
		Vector2 posicion;
		Vector2 limites;
		float velocidad;
		int direccion;
		Color color;
	};
	Fireball fireballs[2] = {
		{ { 650, 580 },{ 520 , 750 }, 100.0f, 1, WHITE },
		{ { 470, 410 },{ 350, 580 }, 100.0f, -1, WHITE }
	};

	struct Jugador
	{
		Vector2 posicion;
		Vector2 velocidad;
		int direccion;
		Color color;
		bool saltando;
	};
	Jugador jugador = { { 50, 520 },{ 400.0f, 0.0f }, 1, WHITE, false };

	float gravedad = 800.0f;

	// definicion de botones y estados
	Vector2 banderaPosicion = { 183.5f, 345.0f };

	Rectangle botonJugar = { 350, 330, 300, 80 };
	Rectangle botonSalir = { 350, 480, 300, 80 };

	enum EstadoJuego
	{
		MENU, JUGANDO, VICTORIA, DERROTA
	};

	EstadoJuego estado = MENU;

	//  variable para timer
	float tiempoTranscurrido = 0.0f;

	while (!WindowShouldClose())
	{

		//// LOGICA
		Vector2 mouse = GetMousePosition();
		float posicionAnteriorY = jugador.posicion.y;
		float posicionAnteriorX = jugador.posicion.x;

		// cambio de estados
		switch (estado)
		{
		case MENU:
		{
			// mouse menu
			if (CheckCollisionPointRec(mouse, { botonJugar.x, botonJugar.y, botonJugar.width, botonJugar.height }))
			{
				if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
				{
					tiempoTranscurrido = 0.0f;
					estado = JUGANDO;
				}
			}
			if (CheckCollisionPointRec(mouse, { botonSalir.x, botonSalir.y, botonSalir.width, botonSalir.height }))
			{
				if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
				{
					return 0;
				}
			}

			break;
		}
		case JUGANDO:
		{
			tiempoTranscurrido += GetFrameTime();
			// gravedad y condicion de derrota si cae del mapa
			jugador.velocidad.y += gravedad * GetFrameTime();
			jugador.posicion.y += jugador.velocidad.y * GetFrameTime();
			if (jugador.posicion.y > 700)
			{
				estado = DERROTA;
			}

			// movimiento del jugador con teclas A y D
			if (IsKeyDown(KEY_A) && jugador.posicion.x > 0)
			{
				jugador.posicion.x -= jugador.velocidad.x * GetFrameTime();
				jugador.direccion = -1;
			};
			if (IsKeyDown(KEY_D) && jugador.posicion.x < 922)
			{
				jugador.posicion.x += jugador.velocidad.x * GetFrameTime();
				jugador.direccion = 1;
			};

			// salto con gravedad
			if (IsKeyPressed(KEY_W) && !jugador.saltando)
			{
				jugador.saltando = true;
				jugador.velocidad.y = -400.0f;
				PlaySound(salto);
			}

			// colision del jugador con plataformas y fireballs. Estas correciones son porque el sprite es cabezon y la hitbox queda muy grande en relacion al cuerpo delgado.
			float desplazamientoHitboxX = 10;

			if (jugador.direccion == -1)
			{
				desplazamientoHitboxX = 27;
			}
			Rectangle jugadorRect = { jugador.posicion.x + desplazamientoHitboxX, jugador.posicion.y + 5, (float)personaje.width - 37, (float)personaje.height - 5 };

			// colisiones con plataformas
			float posicionAnteriorHitboxX = posicionAnteriorX + desplazamientoHitboxX;

			for (int i = 0; i < 6; i++)
			{
				Rectangle plataformaRect = { plataformas[i].x, plataformas[i].y, (float)plataforma.width, (float)plataforma.height };

				if (CheckCollisionRecs(jugadorRect, plataformaRect))
				{
					// colision al aterrizar
					if (jugador.velocidad.y > 0 && posicionAnteriorY + jugadorRect.height <= plataformaRect.y)
					{
						jugador.posicion.y = plataformaRect.y - jugadorRect.height;
						jugador.velocidad.y = 0;
						jugador.saltando = false;
					}
					// colision desde abajo
					else if (jugador.velocidad.y < 0 && posicionAnteriorY >= plataformaRect.y + plataformaRect.height)
					{
						jugador.posicion.y = plataformaRect.y + plataformaRect.height;
						jugador.velocidad.y = 0;
						jugador.saltando = true;
					}
					// colision desde los costados izq y der
					else if (jugador.posicion.x > posicionAnteriorX && posicionAnteriorHitboxX + jugadorRect.width <= plataformaRect.x)
					{
						jugador.posicion.x = plataformaRect.x - jugadorRect.width - desplazamientoHitboxX;
					}
					else if (jugador.posicion.x < posicionAnteriorX && posicionAnteriorHitboxX >= plataformaRect.x + plataformaRect.width)
					{
						jugador.posicion.x = plataformaRect.x + plataformaRect.width - desplazamientoHitboxX;
					}
				}
				jugadorRect.x = jugador.posicion.x + desplazamientoHitboxX;
				jugadorRect.y = jugador.posicion.y;
			}

			// colisiones y estado con fireballs
			for (int i = 0; i < 2; i++)
			{
				Rectangle fireballRect = { fireballs[i].posicion.x, fireballs[i].posicion.y, (float)fireball.width, (float)fireball.height };
				if (CheckCollisionRecs(jugadorRect, fireballRect))
				{
					estado = DERROTA;
				}

				// movimiento con cambio de direccion y limites de "patrullaje"
				fireballs[i].posicion.x += fireballs[i].velocidad * fireballs[i].direccion * GetFrameTime();

				if (fireballs[i].posicion.x <= fireballs[i].limites.x)
				{
					fireballs[i].posicion.x = fireballs[i].limites.x;
					fireballs[i].direccion = 1;
				}
				if (fireballs[i].posicion.x >= fireballs[i].limites.y)
				{
					fireballs[i].posicion.x = fireballs[i].limites.y;
					fireballs[i].direccion = -1;
				}
			}

			// colision con bandera y estado de victoria
			Rectangle banderaRect = { banderaPosicion.x + 5, banderaPosicion.y + 25, (float)bandera.width - 15, (float)bandera.height - 25 };
			if (CheckCollisionRecs(jugadorRect, banderaRect))
			{
				estado = VICTORIA;
			}

			break;
		}
		case VICTORIA:
		{
			if (IsKeyPressed(KEY_ESCAPE))
			{
				return 0;
			}
			break;
		}
		case DERROTA:
		{
			// reinicio de variables y estado del personaje
			if (IsKeyPressed(KEY_R))
			{
				jugador.posicion = { 50, 582 };
				jugador.velocidad.y = 0;
				jugador.saltando = false;
				estado = JUGANDO;
				tiempoTranscurrido = 0.0f;
				jugador.direccion = 1;
			}
			if (IsKeyPressed(KEY_ESCAPE))
			{
				return 0;
			}
			break;
		}
		}

		//// DIBUJADO
		BeginDrawing();
		ClearBackground(BLACK);

		// dibujo escenario en los tres estados
		if (estado == JUGANDO || estado == VICTORIA || estado == DERROTA)
		{
			DrawTexture(fondo, 0, 0, WHITE);

			// plataformas
			for (int i = 0; i < 6; i++)
			{
				DrawTexture(plataforma, (int)plataformas[i].x,
					(int)plataformas[i].y, WHITE);
			}

			// fireballs
			for (int i = 0; i < 2; i++)
			{
				// variable para voltear sprite al dibujarlo **
				float ancho = (float)fireball.width * fireballs[i].direccion;

				DrawTexturePro(fireball, { 0, 0, ancho, (float)fireball.height }, { fireballs[i].posicion.x, fireballs[i].posicion.y, (float)fireball.width, (float)fireball.height }, { 0, 0 }, 0.0f, fireballs[i].color);
			}

			// personaje
			Texture2D texturaActual = personaje;
			if (jugador.saltando)
			{
				texturaActual = personajeSalto;
			}

			// **
			float anchoPersonaje = (float)texturaActual.width * jugador.direccion;

			DrawTexturePro(texturaActual, { 0, 0, anchoPersonaje, (float)texturaActual.height }, { jugador.posicion.x, jugador.posicion.y, (float)texturaActual.width, (float)texturaActual.height }, { 0, 0 }, 0.0f, jugador.color);

			DrawText(TextFormat("Coordenadas: %.0f, %.0f", jugador.posicion.x, jugador.posicion.y), 10, 10, 20, RED);

			DrawTexture(bandera, (int)banderaPosicion.x, (int)banderaPosicion.y, YELLOW);

			DrawText(TextFormat("Mouse X: %.0f | Mouse Y: %.0f", mouse.x, mouse.y), 10, 50, 20, RED);

			DrawText(TextFormat("Tiempo: %.1f s", tiempoTranscurrido), 10, 80, 20, RED);
		}

		switch (estado)
		{
		case MENU:
		{
			DrawText("Trabajo Práctico Integrador \n            de Luciano", 120, 150, 50, WHITE);
			DrawRectangleRec(botonJugar, GREEN);
			DrawRectangleRec(botonSalir, RED);

			DrawText("JUGAR", 460, 360, 25, WHITE);
			DrawText("EXIT", 475, 510, 25, WHITE);
			break;
		}

		case JUGANDO:
		{
			break;
		}
		case VICTORIA:
		{
			DrawText("FELICIDADES. Ganaste", 270, 150, 40, RED);
			DrawText("Presiona ESC para salir.", 320, 230, 30, RED);
			break;
		}
		case DERROTA:
		{
			DrawText("PERDISTE", 400, 150, 40, RED);
			DrawText("Presiona R para reiniciar o ESC para salir", 170, 250, 30, RED);

			break;
		}
		}

		EndDrawing();
	}

	UnloadTexture(fondo);
	UnloadTexture(personaje);
	UnloadTexture(personajeSalto);
	UnloadTexture(plataforma);
	UnloadTexture(fireball);
	UnloadTexture(bandera);
	UnloadSound(salto);

	CloseAudioDevice();
	CloseWindow();

	return 0;
}