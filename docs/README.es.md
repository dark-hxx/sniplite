<div align="center">

<img src="../pics/icon.png" width="96" alt="icono de sniplite">

# sniplite

**Una herramienta diminuta y rápida para capturar la pantalla y fijar imágenes, con el núcleo escrito en ensamblador**

[![English](https://img.shields.io/badge/English-eaeef2?style=flat-square)](README.en.md) [![简体中文](https://img.shields.io/badge/%E7%AE%80%E4%BD%93%E4%B8%AD%E6%96%87-eaeef2?style=flat-square)](../README.md) [![繁體中文](https://img.shields.io/badge/%E7%B9%81%E9%AB%94%E4%B8%AD%E6%96%87-eaeef2?style=flat-square)](README.zh-TW.md) [![日本語](https://img.shields.io/badge/%E6%97%A5%E6%9C%AC%E8%AA%9E-eaeef2?style=flat-square)](README.ja.md) [![한국어](https://img.shields.io/badge/%ED%95%9C%EA%B5%AD%EC%96%B4-eaeef2?style=flat-square)](README.ko.md) [![Français](https://img.shields.io/badge/Fran%C3%A7ais-eaeef2?style=flat-square)](README.fr.md) [![Deutsch](https://img.shields.io/badge/Deutsch-eaeef2?style=flat-square)](README.de.md) [![Español](https://img.shields.io/badge/Espa%C3%B1ol-1677e5?style=flat-square)](README.es.md)

[![versión](https://img.shields.io/github/v/tag/dark-hxx/sniplite?sort=date&label=versi%C3%B3n&style=flat-square&color=1677e5)](https://github.com/dark-hxx/sniplite/releases) [![sistema](https://img.shields.io/badge/sistema-Windows%2010%20%2F%2011-3b82f6?style=flat-square)](#descargar) [![licencia](https://img.shields.io/badge/licencia-MIT-3b82f6?style=flat-square)](../LICENSE)

[**Descargar**](#descargar) | [Atajos predeterminados](#atajos-predeterminados) | [Preguntas frecuentes](#preguntas-frecuentes)

<img src="../pics/demo-edit.png" alt="Selecciona una zona y dibuja encima círculos, flechas, texto y números" width="66%">
<br>
<img src="../pics/demo-select.png" alt="Antes de capturar, se detecta la ventana o el control bajo el cursor; la lupa muestra píxeles y colores" width="32.5%"> <img src="../pics/demo-pin.png" alt="Fija en pantalla una captura o un texto; la rueda hace zoom" width="32.5%">
<br>
<img src="../pics/demo-ocr.png" alt="Lee el texto de la selección; una tabla conserva sus columnas" width="66%">
<br>
<img src="../pics/demo-long.png" alt="Desplaza una página y se convierte en una sola captura larga" width="66%">

</div>

## Características

- **Rápido**: pulsa F1 y la captura está ahí, antes que en el 99 % de las herramientas de captura
- **Ligero**: unos 500 KB, sin nada más que instalar; el núcleo de captura y dibujo está escrito en ensamblador
- **Fijar**: fija una captura por encima de todas las ventanas para tenerla a la vista mientras trabajas
- **Flechas curvas** para rodear código o texto. Selecciona una flecha y arrastra sus dos puntos de control interiores para darle forma de curva de Bézier cúbica. Haz doble clic en la curva para enderezarla. La barra de propiedades permite elegir un trazo continuo o discontinuo. Las líneas y las flechas comparten la opción «Trazo degradado». Cada trazo pasa del cian al azul, al magenta y al rojo coral hasta terminar en naranja.
- **Completo**: capturas, imágenes fijadas, flechas, texto, mosaico, foco, lupa: no falta nada
- **Medir**: una regla de pantalla mide la distancia, el tamaño y el ángulo entre dos puntos; Mayús ajusta a 0°/45°/90°, Alt mide desde el centro e Intro copia la lectura; la regla de borde mantiene marcas en el borde superior e izquierdo, con una cruz fina que sigue el ratón, un cuadro de coordenadas y una lupa de píxeles al detenerse
- **Reconocimiento de texto**: lee el texto de una captura, tablas incluidas; un módulo opcional que funciona por completo en tu equipo
- **Capturas con desplazamiento**: desplázate hacia abajo para ampliar la captura y hacia arriba para recortar la parte inferior
- **Grabación**: selecciona una zona y pulsa Ctrl+Shift+R para MP4 (H.264) o Ctrl+Shift+G (GIF en el menú Más) para GIF, con pausa y reanudación; el menú de la bandeja, o un atajo que pongas en la pestaña Atajos de los ajustes, empieza a grabar en cuanto eliges la zona
- **Limpio**: sin anuncios, de código abierto, sin archivos de registro, sin recopilar datos
- **Multilingüe**: 8 idiomas; sigue el de Windows salvo que elijas otro

## Descargar

Descarga el instalador más reciente en [Releases](https://github.com/dark-hxx/sniplite/releases/latest).

También hay dos versiones portables, sin instalación: `sniplite_<versión>_portable_x64.exe`, y `sniplite_<versión>_portable_with_OCR_x64.exe`, que incluye el módulo de reconocimiento de texto.

> [!TIP]
> El icono está en el extremo derecho de la barra de tareas; si no lo ves, haz clic en la flecha pequeña. Para tenerlo siempre a la vista, busca «Otros iconos de la bandeja del sistema» en la configuración de Windows y activa sniplite.

## Atajos predeterminados

| Tecla | Qué hace |
| --- | --- |
| **F1** | Capturar |
| **Shift+F1** | Captura rápida: la pantalla donde está el ratón, directamente a un archivo (la carpeta se elige en los ajustes) |
| **F2** | Selector de color: haz clic para copiar el color y seguir eligiendo; Mayús alterna HEX / RGB; Esc o clic derecho cierra |
| **R** (en el cuentagotas o la regla) | Cambiar entre el cuentagotas y la regla de pantalla |
| **C** (durante una captura) | Copiar el color bajo el cursor |
| **F3** | Fijar en pantalla la imagen o el texto copiado |
| **Shift+F3** | Ocultar / mostrar todas las imágenes fijadas |
| **F4** | Capturar y leer el texto (con el módulo de reconocimiento de texto) |
| **Shift+F4** | Capturar y copiar el texto |
| **Enter** | Copiar la captura |
| **Ctrl+S** | Guardar la captura |
| **Ctrl+T** | Fijar la captura en pantalla |
| **Clic central** | Fijar la captura en pantalla |
| **Ctrl+O** | Reconocer el texto de la selección |
| **Ctrl+Shift+O** | Captura anonimizada |
| **Ctrl+Shift+C** | Copiar el texto de la selección |
| **Ctrl+L** | Captura con desplazamiento: desplaza manualmente para ir uniendo |
| **Ctrl+R** | Escribir la posición y el tamaño de la selección, o elegir uno predefinido |
| **Ctrl+Shift+G** | Grabar la selección como GIF; pulsa el botón de detener o Esc para terminar |
| **Ctrl+Shift+R** | Grabar la selección como vídeo MP4; pulsa el botón de detener o Esc para terminar |
| **Botón de pausa** | Pausa o reanuda la grabación; el tiempo en pausa no aparece en el vídeo |
| **Esc** | Cancelar la captura |
| **Flechas**, **W A S D** | Mover el cursor o la selección un píxel; con Shift, diez |
| **Rueda** | Al capturar: elegir una ventana mayor o menor; al anotar: ajustar de forma continua el grosor o tamaño de texto (con límites); sobre una imagen fijada: zoom |
| **Doble clic** | Cerrar una imagen fijada |

Un clic en la etiqueta de tamaño sobre una selección abre la misma ventana: posición y tamaño en píxeles, como los toma `sniplite capture --rect`, y tamaños predefinidos como 1920 × 1080.

Sin ninguna herramienta elegida, todo lo dibujado sobre una captura se puede arrastrar a otro sitio; con la herramienta Texto, un clic en un texto lo edita y arrastrarlo lo mueve.

Elige Mosaico (Ctrl+7), selecciona **Desenfoque gaussiano** en la barra de propiedades y arrastra para trazar un rectángulo. Sitúa el puntero sobre una zona desenfocada y gira la rueda hacia arriba para aumentar la intensidad o hacia abajo para reducirla. Ctrl+Z deshace el ajuste.

Para aplicar un **contorno degradado** a un rectángulo o una elipse, elige el estilo en la barra de propiedades antes de dibujar o con la figura seleccionada.

Arrastra con la herramienta Rectángulo para dibujar un rectángulo o mantén pulsada Mayús para dibujar un cuadrado. Selecciona la figura y usa los tiradores exteriores para cambiar su tamaño. Arrastra hacia la izquierda el tirador redondo situado dentro de la esquina superior derecha para redondear las esquinas, o hacia la derecha para recuperar los ángulos rectos. En la barra de propiedades del foco, elige **Resaltador de área**, selecciona un color y arrastra sobre el texto. También puedes mover, redimensionar y redondear la zona translúcida.

Mientras escribes un texto, las flechas, Inicio, Fin y un clic mueven el cursor; Mayús o arrastrar selecciona, y lo que escribes sustituye a la selección.

«Capturar y copiar» no tiene tecla hasta que le pongas una en la pestaña Atajos de los ajustes: con ella, la selección se copia en cuanto sueltas el ratón, sin pasar por la barra de herramientas. El cuentagotas tampoco tiene tecla hasta que le pongas una allí; también está en el menú de la bandeja, y `sniplite pick` lo abre. Un clic copia el color bajo el cursor como #RRGGBB, Mayús cambia a R, G, B, y Esc o un clic derecho lo cierra.

## Preguntas frecuentes

**¿Cuánto ocupa?**

Muy poco: menos de 1 MB.

**¿Por qué es tan rápido?**

Las partes que deben ser rápidas (captura, composición, dibujo y la pantalla de captura) están escritas en ensamblador x86-64 y el resto en C, sin el runtime de C. La captura se lee directamente de la tarjeta gráfica y se entrega a Windows para componerla en la GPU, mucho más rápido que los métodos habituales de captura en Windows.

**¿Cómo se compara con otras herramientas?**

| Programa | Descarga | Memoria en reposo | Del atajo a listo |
| --- | --- | --- | --- |
| **sniplite** | 0,4 MB | 11 MB | 12 ms |
| Snipaste 2.11.3 | 19 MB | 50 MB | 121 ms |
| PixPin 3.6.6 | 66 MB | 31 MB | 142 ms |
| Greenshot 1.3.328 | 4 MB | 16 MB | 252 ms |
| Flameshot 15.0.0 | 18 MB | 6 MB | sin medir |
| ShareX 22.4.0 | 139 MB | 58 MB | sin medir |

<sub>Es una prueba informal, solo como referencia.</sub>

**¿Cómo saco el texto de una captura?**

Selecciona una zona y pulsa el botón de texto (Ctrl+O): el texto aparece en un panel junto a la selección, donde puedes seleccionarlo, editarlo y copiarlo. Una tabla conserva sus columnas y se pega en una hoja de cálculo celda por celda, o como Markdown si lo prefieres. Ctrl+Shift+C copia el texto directamente. Hace falta el módulo de reconocimiento de texto (12 MB; los modelos PaddleOCR PP-OCRv6 con ONNX Runtime, todo en tu equipo): instálalo en la pestaña OCR de los ajustes, márcalo en el instalador o usa la versión portable con OCR. Mientras no esté instalado, los botones de texto no se muestran. F4 y Shift+F4 inician una captura que lee o copia el texto al momento.

Seleccione Captura anonimizada en la bandeja o marque una conversación y pulse Ctrl+Shift+O. Requiere el módulo OCR local. En los chats privados y de grupo de WeChat y QQ se pixelan los avatares, los nombres de los participantes y, por defecto, solo los datos detectados, como teléfonos, menciones @ o nombres en presentaciones en chino. Revise, deshaga o añada máscaras antes de copiar, guardar o fijar la imagen. Los enlaces HTTP(S) por sí solos no activan una máscara. Puede elegir Línea completa en Preferencias → Captura → Captura anonimizada.

**¿Cómo cojo un color?**

Pulsa F2 (o ejecuta `sniplite pick`) y aparece un selector de color con lupa sobre la pantalla. Haz clic para copiar el color y seguir eligiendo; Mayús alterna entre `#RRGGBB` y `R, G, B`; Esc o el clic derecho lo cierran. Durante una captura normal, C también copia el color bajo el cursor.

**¿Cómo hago una captura larga?**

Selecciona la zona, pulsa Ctrl+L y desplaza la página tú mismo: sniplite la va uniendo sobre la marcha. Una franja junto a la zona muestra el resultado. Enter copia y Esc cancela; también puedes guardarla, fijarla o leer su texto.

**¿Cómo grabo la pantalla?**

Selecciona la zona y pulsa Ctrl+Shift+R (o el botón Grabar) para MP4, o Ctrl+Shift+G (GIF en el menú Más) para GIF: aparece una barra con el mismo estilo que la de captura, con ajustes de formato, FPS, audio, cursor, cuenta atrás e inicio; durante la grabación muestra el tiempo transcurrido, pausa y detener. Pulsa detener o Esc para terminar, y el archivo se guarda en la carpeta configurada, con un aviso. Pulsa pausa (o Ctrl+Shift+P) para pausar, y el tiempo en pausa no aparece en el vídeo; el puntero del ratón también se graba. La grabación usa la tarjeta gráfica (duplicación de escritorio DXGI y Media Foundation), requiere Windows 10 u 11 y cubre un monitor a la vez; el contenido protegido por el hardware (algunos reproductores, vídeo DRM) sale en negro. La barra de grabación no aparece en el vídeo.

**¿Dónde se guardan las capturas?**

Ctrl+S abre el cuadro de diálogo de guardar en la última carpeta que usaste; la primera vez, o si esa carpeta ya no existe, en la carpeta de guardado predeterminada si la cambiaste, y si no, en `Downloads\sniplite\Screenshots`. Las capturas rápidas (Shift+F1) van directamente a la carpeta de guardado predeterminada: `Downloads\sniplite\Screenshots`, mientras no la cambies en la pestaña Captura de los ajustes. Las grabaciones sin carpeta propia van a `Downloads\sniplite\Recordings`; las carpetas que faltan se crean. Marca allí «Guardar también cada captura en un archivo» y cada captura que copies o fijes se guarda también en esa carpeta. En «Formato del nombre», en la misma pestaña, eliges cómo se llaman los archivos, entre unos cuantos formatos de fecha y hora. Si marcas debajo «Empezar el nombre del archivo con:», cada nombre empieza por el programa cuya ventana capturaste, como `Obsidian_sniplite_2026-12-03_10-15-00.png`, o por el título de esa ventana, según lo que elijas en la lista de debajo.

**¿Y si los atajos molestan en un juego?**

En la pestaña Atajos de los ajustes, marca «Ceder los atajos en pantalla completa (juegos, etc.)»: mientras un programa que ocupa toda la pantalla está en primer plano, sniplite libera sus atajos y las teclas le llegan a ese programa; los recupera cuando cambias a otra cosa. Los programas que no se ejecutan a pantalla completa se pueden añadir en «Ceder los atajos a»: escribe nombres de archivo como `game.exe`, separa varios programas con `|` y pulsa «Aplicar». O elige «Desactivar atajos» en el menú de la bandeja: se liberan todos los atajos hasta que vuelvas a elegirlo.

**¿Cuánta memoria usa?**

Unos 50 MB casi siempre, la mayor parte ocupada por el controlador gráfico, y un poco más justo después de capturar. Para usar menos, elige Ligero en la pestaña Captura de los ajustes: unos 2 MB, con capturas más lentas.

**¿Puede abrirse directamente en una captura y cerrarse después?**

Marca «Capturar al abrir y luego salir» en la página General de los ajustes. Así, abrir sniplite inicia una captura al momento, y se cierra al terminarla (y cerrar sus imágenes fijadas). Iniciado con Windows, sigue en la bandeja; mantén Mayús al abrirlo para los ajustes. En la línea de comandos, `sniplite capture --once` hace lo mismo.

**¿Qué deja en mi equipo?**

No necesita permisos de administrador ni toca el registro. Al cambiar un ajuste, o al guardar con el cuadro de diálogo de guardar (que recuerda la carpeta), se crea un archivo de ajustes; bórralo para volver a los valores predeterminados.

**¿Cómo cambio el idioma?**

sniplite sigue el idioma de Windows. Para usar otro, abre los ajustes desde el icono de la bandeja y elígelo en Idioma.

**¿Cómo se actualiza?**

Una vez al día, sniplite pregunta a GitHub si hay una versión más reciente. Si la hay, aparece un aviso abajo a la derecha y un clic lo actualiza. Solo se comprueba el número de versión y no se envía nada; puedes desactivarlo en los ajustes. Las versiones portables no buscan actualizaciones: descarga la nueva en [Releases](https://github.com/dark-hxx/sniplite/releases/latest). Las versiones portables también pueden activar **Iniciar con Windows** en la pestaña General de los ajustes: crea en la carpeta Inicio un acceso directo al EXE actual; si mueves el EXE, vuelve a activarlo.

**¿Cómo se desinstala?**

Haz clic en «Desinstalar sniplite» en la carpeta sniplite del menú Inicio. Se eliminan el programa, sus ajustes y sus accesos directos.

**¿Tiene línea de comandos?**

Sí. Ejecuta `sniplite help` para ver los comandos.


## Traducción en línea

Abre Traducir desde la bandeja para escribir o pegar texto, o desde el panel OCR de una captura o imagen fijada. El original y la traducción aparecen en paralelo; copia el resultado con su botón. La traducción de texto no requiere el módulo OCR.

Ajustes → Traducir permite gestionar Google gratuito integrado y servicios personalizados Chat Completions / HTTP JSON. Introduce URL, modelo y autenticación, guarda, prueba y establece el servicio predeterminado. El texto se envía solo al solicitarlo, sin cambiar automáticamente de proveedor. Las claves de `translate.ini` se cifran para el usuario actual de Windows y deben introducirse de nuevo en otro equipo. La traducción de capturas, « 文/A » de la barra y « Traducir » de OCR mantienen la captura abierta: la imagen traducida cubre la selección y una tarjeta flotante junto a ella cambia idiomas y servicios, alterna original/traducción y copia el texto o la imagen, fija o guarda. Al mover o redimensionar la selección se vuelve a traducir. Se toma el color del fondo y se ajusta el texto al área; si no cabe, se conserva el texto sin exportar una imagen recortada. Elige Sin conexión (Bergamot), indica los idiomas de origen/destino e instala los paquetes necesarios. Los modelos se descargan bajo demanda y no se incluyen en el instalador básico; las solicitudes sin conexión nunca pasan automáticamente a servicios en línea.

La traducción de imágenes agrupa las líneas localmente con line2para. La edición portátil con OCR incluye el modelo. Las demás ediciones descargan unos 3 MB en la primera traducción de imágenes en línea. Para usarlo sin conexión, copie el modelo en `ocr/` de antemano. [Modelo y preparación sin conexión](line2para.md)

Tras seleccionar una región, elige Traducir selección en el menú Más de la barra. Si falta OCR, se abren los ajustes de instalación del módulo.

Traduce el portapapeles o una región desde la bandeja, con tres atajos opcionales sin asignar por defecto. CLI: `sniplite translate --text "Hello" --to es --json`. Admite `--clipboard`, `--stdin` UTF-8, `--image` (requiere OCR), `--list` y cancelación con Ctrl+C. `--window` / `--capture` solo abren la interfaz.

## Ajustes

La barra predeterminada muestra Rectángulo, Elipse, Línea, Flecha, Lápiz, Resaltador, Mosaico y Texto, seguidos de Deshacer, Fijar, OCR (si está instalado), Captura larga, Grabar, Más, Guardar, Cancelar y Copiar. Rehacer y las herramientas/acciones secundarias están en Más. Guardar queda justo antes de Cancelar; Copiar usa el icono de dos hojas. Al desactivar el plegado aparecen todos los elementos habilitados, incluido Rehacer. Se conservan los ajustes personalizados; restablece la página Captura para aplicar los nuevos elementos visibles por defecto.

En **Ajustes → Captura → Barra de anotaciones**, selecciona una herramienta, como el rectángulo o la elipse, y súbela, bájala o desactívala. Los cambios se aplican en la siguiente captura. Al mover una herramienta se conserva su atajo y al desactivarla se desactiva también su atajo.

Los ajustes tienen diez páginas en una barra lateral: General, Captura, Imágenes fijadas, Grabación, Cuentagotas, OCR, Traducir, Atajos, Actualización y Acerca de. La ventana admite temas claro, oscuro y del sistema. Grabación permite configurar MP4/GIF, fotogramas por segundo, audio, cuenta atrás, cursor y resaltado de clics. El menú de la bandeja muestra el submenú de imágenes fijadas solo cuando existen, y permite pausar, reanudar o detener una grabación. La regla, las escalas de los bordes y la retícula están en el submenú de la regla; Actualización y Acerca de están en los ajustes. `sniplite settings record` abre Grabación directamente; también admite `capture`, `pin`, `picker`, `hotkeys`, `ocr`, `translate`, `update` y `about`.

## Compilarlo tú mismo

Instala [w64devkit](https://github.com/skeeto/w64devkit) (u otro MinGW-w64), añade su carpeta `bin` al PATH y ejecuta `build.bat`; los programas aparecen en la carpeta `build`. El código está en `src`: las partes rápidas son archivos en ensamblador (`.S`), ensamblados por gcc con el ensamblador de GNU, y el resto es C (`.c`). No se enlaza el runtime de C, solo las bibliotecas del sistema que trae Windows.

## Licencia

[MIT](../LICENSE)

## Software libre de terceros

sniplite en sí solo usa las bibliotecas del sistema de Windows. El módulo opcional de reconocimiento de texto es obra de otros y se distribuye sin cambios, con sus licencias o enlaces a ellas (en la carpeta `ocr` del módulo y en la [página del módulo](https://github.com/MrTangLuyao/sniplite/releases/tag/ocr-2)):

- [ONNX Runtime](https://github.com/microsoft/onnxruntime) 1.26.0, Copyright (c) Microsoft Corporation, licencia MIT
- El runtime de [Microsoft Visual C++](https://learn.microsoft.com/cpp/windows/redistributing-visual-cpp-files) 14.51.36247 que ONNX Runtime necesita (`msvcp140.dll`, `msvcp140_1.dll`, `vcruntime140.dll`, `vcruntime140_1.dll`), Copyright (c) Microsoft Corporation, no es de código abierto: se redistribuye según los [términos de licencia](https://visualstudio.microsoft.com/license-terms/) de Microsoft
- Los modelos PP-OCRv6 de [PaddleOCR](https://github.com/PaddlePaddle/PaddleOCR), Copyright (c) PaddlePaddle Authors, licencia Apache 2.0
- Su versión ONNX procede de [RapidOCR](https://github.com/RapidAI/RapidOCR), licencia Apache 2.0
