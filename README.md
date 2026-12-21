# Adventure Simulation Engine

Versión de portafolio de un proyecto académico en equipo.

Motor de simulación de aventuras desarrollado en C++20. Carga un mundo desde archivos de texto, administra un personaje y su inventario, procesa eventos y combates, y genera un reporte final de la aventura.

## Funcionalidades

- Carga de habitaciones, personaje, objetos y eventos desde archivos de texto.
- Exploración del mapa, encuentro con enemigos y resolución de eventos.
- Gestión de salud e inventario.
- Registro de acciones y generación de un reporte con el resultado, habitaciones visitadas, inventario y eventos completados.

## Estructura

- `src/`: implementación del motor, entidades, mundo, simulación y entrada/salida.
- `include/`: interfaces y declaraciones de clases.
- `data/`: mundo, personaje, objetos y eventos de demostración.
- `outputFiles/`: archivos de registro y reporte generados por la simulación.

## Compilación y ejecución

Requiere CMake 3.20 o posterior y un compilador con soporte para C++20.

```bash
cmake -S . -B build
cmake --build build
mkdir -p outputFiles
cd build
./Proyecto02
```

Ejecuta el programa desde `build/` para que las rutas relativas a los datos y los reportes sean correctas. En Windows, utiliza el ejecutable correspondiente a la configuración de CMake.

Los resultados se guardan en `outputFiles/adventure_log.txt` y `outputFiles/final_report.txt`.

## Equipo

- Isaias Jimenez Herrera
- Isaac Hernandez Vargas
- Daniel Sequeira Vindas

Proyecto académico de Programación II, Universidad Nacional.
