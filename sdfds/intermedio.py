import numpy as np
import time

def game_of_life_intermediate(world, steps):
    """Versión intermedia del Juego de la Vida: usa halo para evitar ifs."""
    rows, cols = world.shape
    
    # Añadir un halo (borde) de ceros alrededor
    world = np.pad(world, pad_width=1, mode='constant', constant_values=0)
    
    for _ in range(steps):
        new_world = np.zeros_like(world)
        
        # Recorremos solo la parte interna
        for i in range(1, rows + 1):
            for j in range(1, cols + 1):
                # Contar vecinos (sin ifs)
                total = (
                    world[i-1, j-1] + world[i-1, j] + world[i-1, j+1] +
                    world[i, j-1] + world[i, j+1] +
                    world[i+1, j-1] + world[i+1, j] + world[i+1, j+1]
                )
                
                # Aplicar reglas
                if world[i, j] == 1 and total in (2, 3):
                    new_world[i, j] = 1
                elif world[i, j] == 0 and total == 3:
                    new_world[i, j] = 1
        
        world = new_world
    
    # Eliminar el halo antes de devolver
    return world[1:-1, 1:-1]


if __name__ == "__main__":
    N = 200  # Tamaño de la cuadrícula
    STEPS = 100  # Número de iteraciones
    world = np.random.randint(0, 2, (N, N))  # Mundo inicial aleatorio

    # Medir tiempo
    start = time.time()
    final_world = game_of_life_intermediate(world, STEPS)
    end = time.time()

    print(f"Tamaño: {N}x{N}, pasos: {STEPS}")
    print(f"Tiempo de ejecución: {end - start:.3f} segundos")
