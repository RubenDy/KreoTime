KREO TIME SHIFT — VST3
=====================

Plugin de alineación temporal de audio para Windows.

Controles:
- Offset: -1000 ms a +1000 ms.
- Valores positivos: retardan la señal.
- Valores negativos: adelantan la señal mediante la compensación de latencia del host.
- Precisión del control: 0.01 ms.
- Botón para regresar a cero.
- Soporta canales mono y estéreo.
- No cambia el tono ni la velocidad de reproducción.

Compilación:
Este repositorio compila el plugin VST3 mediante GitHub Actions en Windows.
La compilación requiere descargar JUCE 8.0.6 desde su repositorio oficial.

Nota:
El plugin declara 1000 ms de latencia fija para permitir el desplazamiento negativo
mediante la compensación de latencia del DAW. El comportamiento debe comprobarse
en el host de destino (por ejemplo, FL Studio).