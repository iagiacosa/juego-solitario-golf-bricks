#Conjunto de Juegos en C++ (Solitario, Golf y Brick Breaker)

Tres minijuegos clásicos desarrollados en **C++** utilizando la librería multimedia **SFML** y el entorno de desarrollo **Zinjai**. El proyecto cuenta con un menú principal interactivo, sistema de monedas/puntajes y tabla de posiciones persistente.

## Juegos incluidos

* **Solitario:** Juego de cartas clásico con mazo completo, detección de movimientos y tablero interactivo.
  <img width="1186" height="960" alt="image" src="https://github.com/user-attachments/assets/b46a3200-c4aa-457a-8cf2-e5aaef4ca271" />

* **Mini Golf:** Juego de puntería y física básica con obstáculos de agua, arena y bloques.
* **Brick Breaker:** Arcade clásico de romper ladrillos con rebote de pelota y distintos niveles/bloques.
<img width="598" height="893" alt="image" src="https://github.com/user-attachments/assets/dec1c1a2-7c63-4d17-89d0-eef05e844ff9" />

## Cómo jugar (Windows - sin instalar nada)

1. Haz clic en el botón verde **Code** arriba a la derecha y selecciona **Download ZIP**.
2. Descomprime el archivo `.zip` en tu computadora.
3. Entra a la carpeta `Release_Win32`.
4. Haz doble clic en **`juegomocs3.exe`** para iniciar el juego.

> **Nota:** NO MOVER `juegomocs3.exe` fuera de `Release_Win32`, ya que necesita las librerías `.dll` de SFML, las imágenes y las fuentes que están en esa misma carpeta para funcionar.

## Cómo compilar desde el código fuente

1. Abre el archivo de proyecto `.zpr` utilizando **Zinjai** (con soporte para **SFML 2** configurado).
2. Asegúrate de que el directorio de ejecución apunte a la carpeta raíz donde se encuentran los recursos (`.png`, `.ttf`, `.dat`).
3. Presiona **Compilar y Ejecutar**.

## Tecnologías utilizadas

* **Lenguaje:** C++
* **Librería gráfica y de audio:** SFML 2
* **IDE:** Zinjai
