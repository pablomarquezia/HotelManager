- Header y fuente de clase "Fecha" hechos con inteligencia artificial, modelo "Big Pickle"

- Pruebas corridas con inteligencia artificial, modelo "Big Pickle"

- Diseño de las funciones de carga y escritura de archivos hechas con inteligencia artificial, modelo "Big Pickle"

- Corrección de la IA:
  En la primera corrida, "HabitacionCompartida" salía con todo en 0 al cargar. La causa estaba en HabitacionCompartida.cpp: el constructor llamaba a Habitacion(...) dentro del cuerpo, lo que crea un temporal y no inicializa la base. Lo corregí para usar lista de inicialización:

  HabitacionCompartida::HabitacionCompartida(...)
      : Habitacion(numero, piso, capacidad, precio, disponible) {}

- Handlers (eventos del GUI) implementados con inteligencia artificial, modelo "Big Pickle"

- Corrección de la IA: problema de chartype por codificación en_US.UTF8 al compilar el proyecto

- Diseño de la clase optimizadora para creación de reservas hecho con inteligencia artificial, modelo no registrado

- Fase 1 (2026-12-09): se agregaron reservas_meta.dat (ID estable y precio congelado), estadias.dat (check-in/check-out y nombres reales) y pagos.dat (pagos y devoluciones). reservas.dat conserva su formato original. Se agregó la acción Pagar y el reporte de ocupación, huéspedes hospedados, ingresos cobrados y saldo pendiente.

- Ajuste UI (2026-12-10): el botón Modificar usa el mismo formulario de reservas (solo permite cambiar salida y huéspedes), los botones quedan en dos columnas al pie del formulario y el simulador pausado conserva la fecha simulada para que el check-out use la fecha correcta.

- Ajuste reservas/clientes (2026-12-14): check-out usa la hora efectiva aunque el simulador esté pausado; "Modificar" reutiliza el formulario de reservas (solo salida y huéspedes) y recalcula el total; DNI con autocompletado; aviso de vencimiento desde las 10:00 y baja automática a las 15:00 (sin devolución de pagos) si no hubo check-in; reservas finalizadas sin check-in permiten dar de baja o mantener; check-in registra datos completos de todas las personas hospedadas; pestaña "Clientes" muestra titulares y huéspedes reales con conteo de reservas/estadías; estadias.dat versión 2 guarda DNIs (compatible con versión 1).

- Corrección de estabilidad (2026-12-14): se corrigieron llamadas a wxString::Format en WinHotel.cpp que pasaban objetos o temporales wxString a "%s" (CopiarTexto, combo de habitaciones, mensajes de check-out y diálogo de vencimiento). Eran la causa del segfault dentro de wxFormatString::AsWChar(). También se evitó el doble delete del wxTimer con owner "this": el destructor ahora solo detiene el temporizador.

- Corrección de texto (2026-12-14): el popup de check-in tardío usa wxString::FromUTF8 para el mensaje y el título, de modo que se lean correctamente acentos y signos de interrogación.

- Pagos y noches extra (2026-12-14): RegistrarPago recibe FechaHora y valida contra SaldoPendienteReserva(id, ahora), que incluye los cargos por noches extra. El check-out deja el cargo extra pendiente en vez de registrarlo automáticamente como pago; el resumen y el comprobante también muestran ese saldo. CalcularCargosExtraPendientes usa la fecha real de salida cuando la estadía ya finalizó, para que el pendiente no siga creciendo al avanzar el simulador.

- Documentación (2026-12-14): se alineó la documentación con la implementación vigente: aviso de vencimiento desde las 10:00 del día de check-in y baja automática a las 15:00. Se actualizaron docs/modelo_objetos.txt, docs/uso_ia.txt, dist/README.txt y este archivo; notas.md se normalizó a UTF-8.

- Instalador (2026-12-14): se agregó `packaging/` con `build-package.sh`, `install.sh`, `uninstall.sh`, lanzador portable y `VERSION`. El paquete se instala en `~/.local` sin sudo, conserva los `.dat` en `~/.local/share/HotelManager/data` y no versiona binarios en GitHub; el binario se publica como release asset.
