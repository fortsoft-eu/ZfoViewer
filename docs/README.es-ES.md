# ZFO Viewer

[Čeština](README.cs-CZ.md) · [English (US)](../README.md) · [English (UK)](README.en-GB.md) · [English
(Australia)](README.en-AU.md) · [Deutsch](README.de-DE.md) · [Français](README.fr-FR.md) ·
[Español](README.es-ES.md) · [Italiano](README.it-IT.md) · [Português](README.pt-PT.md) ·
[Polski](README.pl-PL.md) · [Slovenčina](README.sk-SK.md) · [Dansk](README.da-DK.md) ·
[Suomi](README.fi-FI.md) · [Íslenska](README.is-IS.md) · [Norsk (bokmål)](README.nb-NO.md) ·
[Svenska](README.sv-SE.md) · [Türkçe](README.tr-TR.md) · [Eesti](README.et-EE.md) · [Gaeilge](README.ga-IE.md)
· [Lietuvių](README.lt-LT.md) · [Latviešu](README.lv-LV.md) · [Magyar](README.hu-HU.md) ·
[Malti](README.mt-MT.md) · [Nederlands](README.nl-NL.md) · [Română](README.ro-RO.md) ·
[Ελληνικά](README.el-GR.md) · [Bosanski](README.bs-Latn-BA.md) · [Hrvatski](README.hr-HR.md) ·
[Slovenščina](README.sl-SI.md) · [Crnogorski](README.cnr-ME.md) · [Беларуская](README.be-BY.md) ·
[Български](README.bg-BG.md) · [Македонски](README.mk-MK.md) · [Српски](README.sr-Cyrl-RS.md) ·
[Українська](README.uk-UA.md) · [Русский](README.ru-RU.md)

ZFO Viewer lee mensajes checos ISDS y justificantes de notificación en una interfaz nativa Win32.

## ARCHIVOS Y PESTAÑAS

Elija Archivo > Abrir (Ctrl+O) o Abrir carpeta, suelte archivos ZFO en la ventana o en el icono de la
aplicación, o pase nombres de archivos en la línea de comando. Cada mensaje tiene su propia pestaña. Ctrl+Tab
y Ctrl+Shift+Tab cambian de pestaña. Ctrl+W o un clic central cierra una pestaña. Archivo > Cerrar todo cierra
todas las pestañas. El menú Archivo recuerda ocho archivos recientes. Archivo > Guardar una copia como guarda
el ZFO original sin cambios, incluidos el sobre y los archivos adjuntos, y mantiene abierta la pestaña actual
en el archivo original. Alt+F4 sale de la aplicación.

## LECTURA DE MENSAJES

La vista de mensajes muestra todos los metadatos disponibles, incluidos los campos vacíos y las extensiones.
Haga clic en el nombre de un archivo adjunto para abrirlo en su aplicación asociada, o haga clic en Guardar
junto a él para guardar una copia. Haga clic con el botón derecho en el texto, una pestaña o la barra de
estado para acceder al menú contextual correspondiente.

Opciones > Acercar (Ctrl++), Alejar (Ctrl+-) y Tamaño real (100%) (Ctrl+0) cambian el zoom de los mensajes y
la fuente XML. Los atajos admiten tanto el teclado principal como el teclado numérico. Cada pestaña conserva
su propio zoom.

## FUENTE XML Y EXPORTACIÓN

“Resaltado en color” activa o desactiva los colores de la vista actual. Los ajustes del mensaje y del XML son
independientes. Opciones > Ver fuente XML (Ctrl+U) abre XML formateado en una nueva pestaña. Este comando está
deshabilitado en una pestaña de origen. Al repetir el comando se selecciona la pestaña de origen existente.
Archivo > Exportar (Ctrl+E) ofrece ANSI, UTF-8, UTF-8 BOM, UTF-16 BE BOM, UTF-16 LE BOM, RTF, ODT, DOCX, HTML
4.01 Strict, XHTML 1.1, XML, BMP, GIF, JPEG, PNG, TIFF, WebP. ODT y DOCX no requieren Office. La exportación
XML utiliza la misma sangría que la vista de origen.

## BUSCAR

“Buscar” (Ctrl+F) busca en el mensaje activo, XML, ayuda o licencia. F3 busca la siguiente coincidencia y
Shift+F3 la anterior. Las opciones controlan mayúsculas, dirección, palabras completas y límites de línea. Las
expresiones regulares usan ECMAScript con coincidencia multilínea; en ese modo se desactivan las opciones
separadas de palabras y límites de línea. El historial también restaura las opciones de la búsqueda elegida.

## IMPRIMIR

“Configurar página” establece márgenes y ajustes de impresión. “Imprimir” (Ctrl+P) imprime el mensaje activo,
XML, ayuda o texto de licencia.

## PREFERENCIAS

“Preferencias” (Ctrl+G) ofrece 36 idiomas de interfaz y ayuda. El primer inicio utiliza el idioma de Windows,
o inglés estadounidense si no está disponible; la selección manual se recuerda. Las fuentes del mensaje y del
XML se eligen por separado. Los botones de valores predeterminados restauran la fuente de mensajes del sistema
y Consolas de 9 puntos para XML, sin cambiar la interfaz, la ayuda ni la licencia. Ambos resaltados están
activados inicialmente; en los mensajes solo se colorean los encabezados de sección. Los límites iniciales son
80 caracteres para las pestañas y 40 para el título; se admite de 8 a 255. Cerrar con doble clic, permitir
varias instancias y el desplazamiento suave están desactivados inicialmente. “Recordar los últimos archivos
abiertos” también está desactivado. Al activarlo, el próximo inicio sin archivos como argumentos restaura los
mensajes abiertos al salir y omite los archivos que faltan. La lista de archivos recientes no depende de esta
opción. «Borrar» vacía la lista inmediatamente. Aceptar y “Aplicar” guardan los cambios; “Cancelar” descarta
los posteriores a la última aplicación.

## HERRAMIENTAS

“Herramientas” > “Cambiar nombre y eliminar duplicados” abre la herramienta. Elija una carpeta y pase los
componentes a la lista derecha con las flechas o con doble clic; arriba y abajo cambian el orden. Disponibles:
Fecha de notificación (YYYYMMDD); Fecha de notificación (YYYY-MM-DD); Hora de notificación (HHMM); Hora de
notificación (HH.MM); ID de mensaje; Recibido/enviado (R/E); ID de mi buzón de datos; Asunto (ASCII).
Selección inicial: Fecha de notificación (YYYY-MM-DD); ID de mensaje; Recibido/enviado; Asunto (ASCII); la
hora no está seleccionada. Separadores: Espacio; Guion; Guion bajo. La vista previa muestra el nombre.

Los datos proceden del XML, nunca del nombre anterior. Su buzón es el del destinatario en mensajes recibidos y
el del remitente en enviados. La fecha y hora usan dmAcceptanceTime en CET/CEST, no el depósito en el buzón.
Si faltan datos necesarios, el archivo no se renombra. Primero se convierte el asunto a ASCII; después solo se
recorta el asunto, sin puntos suspensivos, para que el nombre completo con separadores, número y extensión
respete la longitud de nombres de pestaña. Las coincidencias de nombre añaden [1], [2], etc.

“Convertir” también recorre las subcarpetas y renombra progresivamente los ZFO en su ubicación original. La
barra de estado muestra la ruta actual y después el resultado. Durante el proceso se bloquean los ajustes y el
cierre; el formulario permanece abierto al terminar. Se recuerdan selección, orden y separador. La carpeta
solo se guarda si cambia su texto y existe.

Los duplicados deben tener el mismo ID, sentido y contenido completo, incluidos los adjuntos. Los antiguos se
eliminarán permanentemente; quedará la copia con el sello de tiempo de firma o archivo más reciente del sobre
CMS. El contenido completo se vuelve a comparar con los archivos bloqueados antes de borrar. La herramienta no
verifica firmas ni decodifica adjuntos. Un sello ilegible impide el borrado automático. Los archivos
desaparecidos, modificados o que no se pueden bloquear se omiten; se muestra una advertencia después de
procesar los demás.

## FIRMAS

El visor comprueba sin conexión las firmas criptográficas del sobre CMS y de los tokens de sello de tiempo. La
herramienta de renombrado compara el contenido y lee los sellos de tiempo sin verificar firmas. No se
comprueban la confianza en los certificados, su revocación, la vinculación del sello de tiempo con el mensaje
ni la validez de la firma a largo plazo.

## Compilación

Abra ZfoViewer.slnx en Visual Studio 2026 o utilice un símbolo del sistema para desarrolladores:

```text
msbuild ZfoViewer.slnx /p:Configuration=Release /p:Platform=x86
```

El proyecto está dirigido a Windows Vista y versiones posteriores, utilizando v145, Windows SDK 10.0, Unicode
Win32, C++20 y un tiempo de ejecución de C++ vinculado estáticamente en la configuración Release. Las
advertencias del compilador utilizan el nivel 4 (`/W4`) en ambas configuraciones. Windows XP no es compatible.
Los resultados de la compilación van a la raíz de la solución, bajo el nombre de configuración seleccionado.

El paso de preparación de recursos comprime la DLL WebP proporcionada. PackageRelease.ps1 se basa en el flujo
de trabajo de firma y empaquetado existente y opera en un ejecutable Release ya compilado. Empaquetar y firmar
son acciones de usuario independientes; una compilación normal no crea un ZIP.

La aplicación tiene licencia MIT. El libwebp incluido utiliza su propia licencia; consulte
[license.txt](../license.txt).
