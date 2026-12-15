# HotelManager - Resumen del Software

## Descripción General

HotelManager es una aplicación de escritorio para la gestión hotelera, desarrollada en C++14 con el framework wxWidgets 3.x. El sistema permite gestionar habitaciones, huéspedes, reservas, estadías y pagos, con una interfaz gráfica completa (WinHotel) y un simulador de tiempo para testing y demostración.

## Credenciales de Prueba

- **admin / admin123**: Administrador
- **recepcion / rec123**: Recepcionista
- **mantenimiento / mant123**: Mantenimiento

## Distribución

`packaging/build-package.sh` compila release y genera `dist/HotelManager-<VERSION>.tar.gz` con el binario, la documentación, `install.sh`, `uninstall.sh` y un lanzador portable.

`install.sh` instala en `~/.local/share/HotelManager` sin sudo, crea el comando `~/.local/bin/hotelmanager` y guarda los archivos `.dat` en `~/.local/share/HotelManager/data`. `uninstall.sh` conserva los datos salvo que se use `--purge`. El binario no se versiona en GitHub: se publica como asset de release.
  
## Arquitectura y Clases Principales

### 1. Habitación (Habitacion)
- **Responsabilidad**: Representa una habitación del hotel con características físicas y tarifa base.
- **Atributos clave**: número, piso, capacidad, precio, disponible.
- **Métodos**: CalcularTarifa(noches, huespedes), Tipo()->TipoHabitacion, Disponibilidad(bool).
- **Subclases**:
  - **HabitacionSuite**: Agrega servicio premium (bool) e interés por servicio (float).
  - **HabitacionCompartida**: Tarifa por persona/noche; admite reservas simultáneas siempre que la suma de huéspedes por noche no supere la capacidad.

### 2. Huesped
- **Responsabilidad**: Datos de un huésped/cliente (DNI, nombre, apellido, correo).
- Se usa tanto para titulares de reserva como para las personas realmente hospedadas en el check-in.
### 3. Reserva
- **Responsabilidad**: Representa una reserva de habitación por un rango de fechas.
- **Convención de fechas**: intervalo [entrada, salida). Entrada y salida iguales implica 0 noches y se rechaza.
- **Atributos clave**: idReserva, numeroHabitacion, dniResponsable, cantidadHuespedes, fechaInicio, fechaSalida, precioNoche, tarifaPorPersona, fechaCreacion, fechaVencimientoValida, horaLimiteCheckIn.
- **Estados derivados** (método Estado(FechaHora)):
  - Futura: antes del día de check-in, o el día de check-in antes de las 10:00.
  - Tardia: día de check-in desde las 10:00 y sin check-in registrado.
  - EnCurso: después del check-in y antes de fechaSalida.
  - Finalizada: fecha >= fechaSalida.
- **Lógica de validez**: estaVencida(FechaHora), estaEnVentanaLateCheckin(FechaHora).
- **Extensibilidad**: ExtenderCheckIn(idReserva, nuevaHoraLimite, precioLate) extiende el vencimiento con precio ajustado.
- **Precio congelado** al reservar mediante setPrecioSnapshot().
### 4. Estadia
- **Responsabilidad**: Registro de una estadía real (check-in/check-out efectivos).
- **Atributos**: idReserva, numeroHabitacion, fechaCheckIn, fechaCheckOut, estado, cantidadHuespedes, nombresHuespedes[], dnisHuespedes[], usuarioCheckIn, usuarioCheckOut, observaciones.
- **Relaciones**: 1:1 con Reserva (por idReserva) y N:M con Huesped por DNI.
### 5. Pago
- **Responsabilidad**: Registro de un movimiento económico asociado a una reserva.
- **Atributos**: id, idReserva, fecha, monto, metodo (Efectivo/Tarjeta/Transferencia/Otro), tipo (Sena/Saldo/Devolucion), usuario, observaciones.
- **Tipos de pago**:
  - Sena: primer pago al reservar.
  - Saldo: pagos posteriores.
  - Devolución: reintegro por check-out temprano.
- **Nota**: Los cargos por noches extra NO se registran automáticamente como pago; quedan pendientes y se cobran desde la acción "Pagar".
### 6. GestorHotel (fachada/agregador)
- **Responsabilidad**: Núcleo de lógica de negocio y persistencia.
- **Colecciones**: habitaciones[], huespedes[], reservas[], estadias[], pagos[].
- **Operaciones CRUD** de habitaciones, huéspedes y reservas.
- **Check-in**: RegistrarCheckIn(idReserva, FechaHora, vector<Huesped>, usuario). Exige exactamente cantidadHuespedes, DNIs únicos, registra/actualiza todos los huéspedes.
- **Check-out**: RegistrarCheckOut(idReserva, Fecha, usuario). Usa la hora efectiva. Early check-out prorratea noches efectivas (mínimo 1) y devuelve excedente si corresponde. Late check-out deja el cargo extra pendiente.
- **Pagos**: RegistrarPago(idReserva, monto, metodo, FechaHora, usuario, observaciones), TotalPagadoReserva(), SaldoPendienteReserva(id) y CalcularCargosExtraPendientes().
- **Baja por no-show**: EliminarReservaNoShow() elimina la reserva, libera la habitación y conserva los pagos.
- **Vencimientos**: Estado Tardía desde las 10:00 del día de check-in; aviso desde las 10:00; baja automática a las 15:00 si no hubo check-in.
- **Persistencia binaria**: habitaciones.dat, huespedes.dat, reservas.dat, reservas_meta.dat, estadias.dat, pagos.dat.
### 7. Simulador
- **Responsabilidad**: Simulación de tiempo para testing y demostración.
- **Tick callback** cada segundo, con velocidad configurable.
- **ObtenerHoraActualEfectiva()** -> FechaHora.
- Antes del primer Play se usa la hora real; una vez iniciado, la pausa congela la hora simulada.
### 8. WinHotel (UI principal, wxWidgets)
- **Responsabilidad**: Interfaz gráfica completa.
- **Grillas**: habitaciones, clientes, reservas, estadías (con filtros).
- **Pestaña "Clientes"**: columnas DNI, Nombre, Apellido, Correo, Reservas, Estadías; incluye titulares y huéspedes reales.
- **Formularios**: ABMC de habitaciones, clientes y reservas.
- **Modificar**: Reutiliza el formulario de reservas: solo permite cambiar fecha de salida y cantidad de huéspedes; habitación, DNI y entrada quedan bloqueados.
- **Check-in**: Diálogo con una fila por persona hospedada y datos completos (DNI, nombre, apellido, correo); aviso de check-in tardío desde las 10:00.
- **Pagar**: Acción separada del check-in; muestra total base, cargos extra y saldo pendiente.
- **Diálogos**: DialogCheckIn, PagoDialog, DialogOpciones (optimizador).
- **Notificaciones automáticas**: aviso de vencimiento desde 10:00, baja 15:00, no-show finalizadas y estadías vencidas sin check-out.
- **Permisos por rol**: Admin / Recepcionista / Mantenimiento.
### 9. Sesión / NivelUsuario
- **Responsabilidad**: Autenticación y autorización (Administrador, Recepcionista, Mantenimiento).
## Relaciones entre Clases

```
GestorHotel 1 ---- * Habitacion       (composición)
GestorHotel 1 ---- * Huesped          (agregación)
GestorHotel 1 ---- * Reserva          (agregación)
GestorHotel 1 ---- * Estadia          (agregación)
GestorHotel 1 ---- * Pago             (agregación)

Reserva * ---- 1 Habitacion           (asociación)
Reserva 1 ---- 1 Huesped (titular)    (asociación por DNI)
Estadia 1 ---- 1 Reserva              (asociación por idReserva)
Pago 1 ---- 1 Reserva                 (asociación por idReserva; puede quedar huérfano tras baja por no-show)
Estadia * ---- * Huesped              (asociación por DNI en dnisHuespedes[])

WinHotel ---- GestorHotel             (dependencia)
WinHotel ---- Simulador               (dependencia)
WinHotel ---- OptimizadorReservas     (dependencia, bajo demanda)
WinHotel ---- Sesion                  (dependencia, permisos UI)
```
## Persistencia

Archivos binarios para persistencia de datos:
- **habitaciones.dat**: Estructura de Habitacion: numero, piso, tipo, capacidad, precio, disponibilidad.
- **huespedes.dat**: Struct Huesped plano: dni, nombre, apellido, correo.
- **reservas.dat**: Formato histórico: numeroHabitacion, dniResponsable, cantidadHuespedes, fechaInicio, fechaSalida.
- **reservas_meta.dat**: IDReserva estable, precioNoche congelado al momento del check-in.
- **estadias.dat**: check-in/out, estado, cantidadHuespedes, nombres y DNIs de los hospedados (versión 2, compatible con versión 1).
- **pagos.dat**: id, idReserva, fecha, monto, metodoPago, tipoPago: Saldo/Devolución.

**Carga**: habitaciones -> huespedes -> reservas -> relink -> meta -> estadias -> pagos.
**Escritura atómica**: archivo .tmp + rename.
## Reglas de Negocio Clave

- **Disponibilidad**: Estándar/suite = exclusiva (1 reserva por noche). Compartida = por plaza (suma cantHuespedes <= capacidad por noche).
- **Check-in**: Valida rango [fechaInicio, fechaSalida), exactamente cantidadHuespedes y DNIs únicos. Todos los huéspedes deben tener datos.
- **Check-in temprano (< 10:00)**: Permite el ingreso con recargo configurable.
- **Check-out**: Bloquea si SaldoPendienteReserva > 0 (incluye extras cuando se calcula con la hora efectiva). Early check-out -> prorrateo; Late check-out -> cargo por noche extra pendiente de cobro.
- **Vencimiento reservas**: Estado Tardía y aviso desde las 10:00 del día de check-in; baja automática a las 15:00 (EliminarReservaNoShow), conserva pagos.
- **Precio congelado** al reservar (setPrecioSnapshot), inmune a cambios de tarifa posterior.
## Compilación

- **Estándar**: C++14
- **Framework**: wxWidgets 3.x
- **Fuentes wxFormBuilder**: `wxfb_project(en_curso).fbp`. No editar a mano `wxfb_project.h/.cpp`; regenerar desde el `.fbp`.
- **Build**: ZinjaI project (HotelManager.zpr) o g++ manual:
  `g++ -std=c++14 *.cpp `wx-config --cppflags --libs` -o HotelManager`
- **Configuraciones**: Linux_Debug, Linux_Release, Win32_Debug, Win32_Release, MacOS_Debug, MacOS_Release.

## Licencia

Proyecto académico - HotelManager - Trabajo Práctico Final de Programación Orientada a Objetos. Desarrollado con C++14, wxWidgets 3.2, ZinjaI.
