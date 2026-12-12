# FL8 RENDER 0.2.0

En 0.3.0, el boton Versiones se sustituye por la flecha integrada en **B RENDER**. El resto del flujo descrito aqui se conserva.

## Interfaz

- A/B indica en naranja la fuente que se esta escuchando. El cambio se aplica en un limite de bloque de audio y conserva el instante, incluso entre fuentes con frecuencias distintas.
- **Versiones**, dentro de Comparacion, abre el historial de renders. Elegir otra version conserva la posicion si pertenece al mismo original; al cambiar de original empieza en su inicio.
- Se separan **Procesamiento** y **Formato de salida**. Se conservan las casillas naranjas, el transporte original FL8, los dos idiomas y el tamaño de ventana.
- El indicador **FL Studio 8** es fijo. No abre un selector de instalacion.
- No se añaden medidores en tiempo real: es una herramienta de render offline.

## Archivos y lotes

Arrastrar una carpeta a la vista principal o a Lotes importa sus audios y subcarpetas. Tambien existe **Agregar carpeta**. Las copias de trabajo quedan dentro de la carpeta de proyecto elegida; no se siguen enlaces simbolicos. Se preserva el nombre logico y la estructura al exportar. Los nombres repetidos reciben un nombre libre, sin sustituir el archivo existente.

**Guardar WAV** reutiliza el destino y sufijo configurados en el boton de opciones de Exportacion. El lote recuerda su propia carpeta de salida y usa el mismo sufijo. Una seleccion multiple de filas permite arrastrar sus resultados al DAW.

Lotes muestra progreso por archivo y total, errores destacados y el filtro **Solo errores**. Los detalles del error se muestran al seleccionar la fila o mantener el cursor encima.

Cada avance se guarda en `FL8 Render Bridge/Sessions` dentro del proyecto. Si el DAW restaura un estado anterior, se recupera el registro mas reciente de esa instancia. **Recuperar lote** permite buscar el ultimo lote guardado en el proyecto elegido. **Reanudar lote** verifica los resultados existentes: solo omite un archivo si coinciden sus ajustes, el contenido de entrada y la huella del archivo de salida.

Para normalizacion conjunta de stems, se conservan etapas float de 32 bits en `FL8 Render Bridge/Batch stages`. Si se cancela antes de publicar, la siguiente ejecucion puede reutilizarlas. La normalizacion conjunta no publica un grupo parcial si falla un render. Los stems mantienen su silencio inicial y su duracion; el recorte de silencio pertenece exclusivamente al modo Drumkit.

## Verificacion

Antes de publicar se comprueban duracion, frecuencia, muestras finitas, lectura completa y silencio inesperado. La publicacion usa un archivo temporal y una operacion sin sobrescritura; un nombre ocupado recibe otro nombre disponible. Los resultados float pueden superar 0 dBFS: verificar no añade ganancia, limitacion ni normalizacion oculta.

El historial y el arrastre usan archivos existentes del proyecto; el suavizado de 2 ms de la preescucha no se aplica a los WAV exportados.

## Preparacion del motor

Se reutilizan durante el lote la copia de trabajo preparada y la calibracion compatible con su frecuencia, interpolacion y cadena base. Cada archivo se procesa en una instancia nueva del motor nativo: no se comparte el estado de limitadores, voces o efectos entre muestras. Instancias del puente que renderizan a la vez esperan su turno.

En la prueba local con un stem de 0,5 s: primera ejecucion, aproximadamente 22,3 s; siguientes, 10,6 y 11,0 s. Son medidas de esa prueba y equipo, no un tiempo garantizado. Un recorrido A / otro archivo / A produjo resultados identicos muestra por muestra para A.

## Comprobaciones de esta version

- Regresiones de audio: continuidad bajo bloqueo de interfaz, bucle, transiciones sin salto y fidelidad a igual frecuencia.
- Carpetas anidadas, nombres repetidos, historial, exportacion, arrastre multiple y restauracion del proyecto.
- Cambio A/B sincronizado entre 48 kHz y 44,1 kHz sin deriva de tiempo ni compensacion de nivel.
- Cancelacion y recuperacion reales con FL8, desde un estado antiguo del DAW, en stems normales y normalizacion conjunta.
- Conservacion del primer resultado y reanudacion sin duplicados. Repetir un lote terminado no inicia renders nuevos.
- Conservacion de duracion y silencio inicial; normalizacion conjunta conserva la relacion de ganancias.
- Interfaz en español e ingles; motor fijo, historial en Comparacion y sin medidores añadidos.
