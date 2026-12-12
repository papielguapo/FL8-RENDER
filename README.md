# FL8 RENDER · PAPIELGUAPO

VST3 y aplicacion independiente para Windows x64 que procesan audio offline con una copia local del motor original de FL Studio 8.

![English interface](docs/vst-en.png)

## Version 0.3.0

- Skins rediseñadas para la ventana principal y Lotes: superficies grafito, tipografia consistente, mejor contraste y controles agrupados.
- Zoom con rueda y seleccion con Shift + arrastrar; bucle de la seleccion para comparar fragmentos sin recortar los WAV exportados.
- Edicion de filas: quitar, subir y bajar seleccionadas con menu contextual, Supr y Alt + flechas.
- Aviso discreto si B corresponde a ajustes anteriores, sin impedir escuchar o exportar esa version.
- A/B sincronizado y seleccionado en naranja; **B RENDER** incluye una flecha que abre el historial.
- Exportacion rapida con destino y sufijo recordados, nombres sin sobrescrituras y estructura de carpetas.
- Importacion de carpetas, seleccion multiple de resultados y progreso por archivo y total.
- Lotes recuperables desde el proyecto, verificacion de resultados y reanudacion sin repetir archivos terminados.
- Etapas float recuperables para normalizacion conjunta; stems con inicio y duracion conservados.
- Preparacion y calibracion reutilizadas, con una instancia limpia del motor por render.
- Sin medidores de efecto en tiempo real. Indicador FL Studio 8 fijo; transporte original y casillas naranjas.

[Interfaz y nuevas funciones de 0.3.0](docs/release-0.3.0.md). [Uso y recuperacion de lotes](docs/release-0.2.0.md).

![Lotes](docs/batch.png)

## Funciones

- Audio individual, captura del DAW y procesamiento por lotes de stems y drumkits.
- Stems conserva inicio y duracion; Drumkit ofrece recorte de silencio y fades.
- Comparacion A/B, arrastre de WAV al DAW y audio conservado en la carpeta del proyecto.
- Normalizacion de entrada y salida independientes. En stems se aplica ganancia comun; en drumkits, por muestra.
- Basic sin efectos, Fruity Limiter, Fruity Soft Clipper y ambas cadenas a +5,46 dB.
- 26 presets originales de Maximus disponibles en el master. Los 26 presets se han probado con el motor original. El puente no intenta guardar el proyecto FLP para comprobar la carga; no activa ni modifica la licencia de Maximus.
- Frecuencia de salida del DAW, interpolacion seleccionable y WAV de 16, 24 o 32 bits float.
- Cursor triangular con posicion de reproduccion, cambio de plantillas con rueda y tamaño de ventana persistente.
- Picker Chan en el boton Lotes.

No se promete identidad binaria con cualquier proyecto exportado manualmente desde FL8: depende de la cadena y de la configuracion utilizada.

## Idioma: Español / English

Haz **clic derecho en el logo de la esquina superior izquierda** y selecciona **Español** o **English**. Funciona tanto en la ventana principal como en Lotes. Los botones, ayudas, titulos de dialogos, estados y errores propios del puente cambian sin reiniciar. La eleccion se guarda en las preferencias y en el proyecto del DAW. Los nombres originales de presets y los nombres de archivos se conservan.

![English interface](docs/vst-en.png)

## Instalador

![Instalador](docs/installer.png)

![Componentes](docs/installer-components.png)

Instala el VST3 en Common Files/VST3 y permite añadir la aplicacion independiente. Incluye desinstalador estandar. Una instalacion anterior de FL8 Render Bridge se aparta fuera de la carpeta de escaneo VST3, en Common Files/USER/FL8 RENDER/Backups para evitar dos plugins con el mismo identificador; se conserva como copia, no se elimina.

**Este repositorio publico contiene codigo, recursos de interfaz y capturas. No contiene FLEngine.dll, plugins de Image-Line, claves, una copia de FL8 ni el instalador local que incorpora ese runtime.** Para crear el instalador local se debe aportar una carpeta de payload propia.

## Motor local y configuracion

El puente detecta el runtime junto al plugin o en su instalacion VST3. Antes de renderizar prepara una copia de trabajo en `%LOCALAPPDATA%/USER/FL8 RENDER/Runtime`. FL8 escribe alli su configuracion del navegador, evitando escribir en Program Files. La instalacion original y la licencia no se modifican. Las activaciones y ediciones disponibles siguen dependiendo de una licencia legitima de Image-Line.

## Compilar

Requisitos: Windows, Visual Studio con C++ x86/x64, Windows SDK, CMake, JUCE 8 y Python con `soundfile` y `numpy` para preparar la musica.

1. Compila `Engine/Engine.cpp` como x86 con `/MT` y las bibliotecas user32, gdi32, ole32 y advapi32. `Engine/build.cmd` es un ejemplo.
2. Configura CMake con `-DJUCE_PATH=<JUCE>` y `-DBRIDGE_HELPER=<FL8RenderEngine.exe>`.
3. Compila los targets `FL8RenderBridge_VST3`, `FL8RenderBridge_Standalone` y `BridgeChecks` en Release x64.
4. Para el instalador, prepara una carpeta privada con `FL8 RENDER.exe` y `FL8 RENDER.vst3` completos. Si incluye el runtime, debe estar bajo `Contents/Resources/FL8` dentro del bundle.
5. Ejecuta `scripts/Build-Installer.ps1 -PayloadRoot <carpeta> -Compiler <ISCC.exe> -MusicPath <tu-pista.ogg>`.

El instalador se genera en `Dist`, ignorado por Git. Los recursos y binarios de Image-Line deben proceder de una copia propia y no se publican desde este proyecto.

## Verificacion

Los 26 presets de Maximus y la cadena Limiter > Soft Clipper han completado render, alineacion y duracion original. La configuracion del navegador se escribe en la copia de trabajo del usuario, evitando accesos denegados en Program Files.

`BridgeChecks` comprueba audio, persistencia, estado del proyecto, fuentes, normalizacion, geometria e integracion opcional con FL8. El instalador tiene un modo `/PREVIEW` que no permite instalar y un build de pruebas que confina los archivos a una carpeta elegida, sin crear accesos directos ni registro de desinstalacion.

## Licencias

El codigo propio se distribuye bajo GPL-3.0; JUCE mantiene sus terminos. Los nombres, logos, personajes y recursos originales de FL Studio pertenecen a sus titulares y no quedan relicenciados por la GPL del codigo. El logo del instalador y la musica fueron aportados por el autor del proyecto. Software independiente, sin afiliacion ni respaldo de Image-Line.

### Transporte con teclado

Con la ventana del plugin enfocada, **Espacio** alterna reproduccion y parada conservando la posicion. **Dos pulsaciones seguidas de Espacio** (350 ms) detienen y vuelven al inicio. Mantener la tecla pulsada no repite la accion. Los campos de texto conservan el uso normal del espacio.

### Escucha y flujo de trabajo

Play reproduce el audio seleccionado en bucle hasta pulsar Pausa o Stop. A/B compara los archivos a su nivel real: se ha retirado Match loudness. Las casillas activas son naranjas y los controles se agrupan por carga/render, comparacion/transporte y exportacion. Resample selecciona la interpolacion real del motor FL8; no se incluyen modos de estiramiento que necesiten alterar tono o duracion.

### Continuidad de la escucha

La preescucha conserva sus audios si la interfaz esta ocupada: nunca sustituye un bloque de escucha por la entrada del DAW. Las transiciones de transporte, cursor, A/B y bucle se suavizan durante 2 ms para evitar discontinuidades. El interior del audio a igual frecuencia de muestreo se comprueba muestra por muestra. Este suavizado es exclusivo de la escucha: no modifica los archivos originales, renderizados, exportados o arrastrados. Skin oscura en las vistas principal y de lotes, casillas naranjas y transporte original de FL8.
