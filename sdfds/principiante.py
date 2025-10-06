import numpy as np
import time

def game_of_life_basic(world, steps):
    """Implementación básica del Juego de la Vida con bucles anidados."""
    rows, cols = world.shape
    for _ in range(steps):
        new_world = np.zeros((rows, cols), dtype=int)
        for i in range(rows):
            for j in range(cols):
                # Contar vecinos vivos
                alive = 0
                for x in [-1, 0, 1]:
                    for y in [-1, 0, 1]:
                        if x == 0 and y == 0:
                            continue
                        ni, nj = i + x, j + y
                        if 0 <= ni < rows and 0 <= nj < cols:
                            alive += world[ni, nj]
                
                # Reglas de Conway
                if world[i, j] == 1 and alive in (2, 3):
                    new_world[i, j] = 1
                elif world[i, j] == 0 and alive == 3:
                    new_world[i, j] = 1
        world = new_world
    return world


if __name__ == "__main__":
    # Configuración del mundo
    N = 200  # tamaño de la cuadrícula (puedes cambiar a 500, 1000...)
    STEPS = 100  # número de iteraciones
    world = np.random.randint(0, 2, (N, N))  # mundo aleatorio

    # Medir tiempo
    start = time.time()
    final_world = game_of_life_basic(world, STEPS)
    end = time.time()

    print(f"Tamaño: {N}x{N}, pasos: {STEPS}")
    print(f"Tiempo de ejecución: {end - start:.3f} segundos")
