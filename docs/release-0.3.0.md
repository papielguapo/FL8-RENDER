# FL8 RENDER 0.3.0

## Interfaz

Las ventanas principal y Lotes usan una paleta grafito comun, tipografia Segoe UI, menos marcos y estados de mayor contraste. Se conservan el logo con el gusano, los recursos de FL8, las casillas naranjas, el transporte original y la distribucion elegida: ajustes y acciones arriba, audio en el centro, comparacion y exportacion debajo. No se añaden medidores de efecto.

**A ORIGINAL** y **B RENDER** tienen la misma anchura. Pulsar el cuerpo de B selecciona la escucha; su flecha abre el historial. Son dos zonas de entrada independientes y no hay un boton separado Versiones. El historial puede consultarse aunque el archivo actual todavia no tenga un render.

Un punto ambar en B y su ayuda indican que los ajustes del render elegido son distintos de los actuales. Al escuchar B, la cabecera tambien indica ajustes anteriores. El aviso compara plantilla, interpolacion, bits, frecuencia del DAW y normalizaciones. No altera, borra ni impide exportar la version anterior. Si vuelves a los ajustes originales, desaparece. Los historiales antiguos sin todos los datos solo permiten reconocer las diferencias conocidas de plantilla.

## Zoom y seleccion

- **Rueda vertical:** zoom alrededor del cursor. La rueda horizontal desplaza la vista.
- **Shift + arrastrar:** seleccionar un intervalo. Al soltar, se activa su bucle sin iniciar la reproduccion por si sola.
- **Clic en la regla:** situar el cursor. Si se busca fuera de la seleccion, se desactiva su bucle sin borrar la seleccion.
- **Clic derecho:** repetir seleccion, ajustar zoom a seleccion, ver todo o borrar seleccion.
- **Doble clic o clic central:** volver a la vista completa.
- El arrastre normal del audio al DAW se conserva.

La seleccion se expresa en segundos compartidos entre A/B; funciona aunque sus frecuencias de muestreo difieran. Se conservan en el proyecto la seleccion, el bucle y la vista de zoom. Las transiciones de escucha se suavizan sin modificar los archivos. El zoom usa una imagen de onda almacenada: mover el cursor no vuelve a recorrer el archivo entero en cada repintado.

**La seleccion es de escucha.** Renderizar y exportar sigue procesando el audio completo para conservar los stems.

## Editar lotes

**Editar**, o el clic derecho en una fila, ofrece quitar, subir, bajar o vaciar la cola. Tambien funcionan **Supr** y **Alt + arriba/abajo**. Ctrl y Shift permiten seleccionar varias filas.

Mover grupos conserva el orden relativo de las filas seleccionadas y de las restantes. Quitar filas solo las elimina de la cola: no borra fuentes, renders ni historial. La edicion se bloquea mientras el lote procesa audio o captura. El nuevo orden queda guardado en el registro del proyecto.

Reordenar un grupo terminado no cambia su identidad de normalizacion: se comprueban y reutilizan los resultados existentes sin lanzar trabajos de FL8 nuevos.

## Validacion

Comprobaciones especificas: limites del bucle seleccionado, cambio A/B entre 48 y 44,1 kHz, ausencia de muestras externas al intervalo, seleccion de una muestra sin quedarse en un fundido, restauracion de vista y seleccion, orden de grupos no contiguos, bloqueo de edicion durante el proceso, persistencia de cola y aviso de ajustes anteriores sin modificar el WAV.

Se mantienen las comprobaciones previas de continuidad, fidelidad a igual frecuencia, carpetas, exportacion, cancelacion, recuperacion y normalizacion conjunta con el motor real de FL8. El motor nativo sigue empezando limpio por archivo; se reutilizan preparacion y calibracion verificadas durante el lote.
