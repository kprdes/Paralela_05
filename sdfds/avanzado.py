import numpy as np
import time

def game_of_life_advanced(world, steps):
    """Versión avanzada: operaciones vectorizadas con NumPy."""
    for _ in range(steps):
        # Contar vecinos con desplazamientos
        neighbors = (
            np.roll(np.roll(world, 1, 0), 1, 1) +  # arriba izquierda
            np.roll(world, 1, 0) +                 # arriba
            np.roll(np.roll(world, 1, 0), -1, 1) + # arriba derecha
            np.roll(world, 1, 1) +                 # izquierda
            np.roll(world, -1, 1) +                # derecha
            np.roll(np.roll(world, -1, 0), 1, 1) + # abajo izquierda
            np.roll(world, -1, 0) +                # abajo
            np.roll(np.roll(world, -1, 0), -1, 1)  # abajo derecha
        )

        # Aplicar reglas (sin bucles)
        world = np.where((world == 1) & ((neighbors == 2) | (neighbors == 3)), 1,
                         np.where((world == 0) & (neighbors == 3), 1, 0))
    return world


if __name__ == "__main__":
    N = 200   # tamaño de la cuadrícula
    STEPS = 100
    world = np.random.randint(0, 2, (N, N))

    start = time.time()
    final_world = game_of_life_advanced(world, STEPS)
    end = time.time()

    print(f"Tamaño: {N}x{N}, pasos: {STEPS}")
    print(f"Tiempo de ejecución: {end - start:.3f} segundos")
