# Clases principales y sus responsabilidades

HABITACIÓN  
Responsabilidad: representar una habitación del hotel con sus características físicas y su tarifa base. Es la clase base concreta; el tipo "Estándar" se representa con un objeto Habitacion.  
Atributos clave: número, piso, capacidad, precio, disponible.  
Métodos: CalcularTarifa(noches, huéspedes), Tipo() \-\> TipoHabitacion, Disponibilidad(bool).  
Subclases:

* HabitacionSuite: agrega servicio premium (bool) e interés por servicio (float).  
* HabitacionCompartida: tarifa por persona/noche; admite reservas simultáneas siempre que la suma de huéspedes por noche no supere la capacidad.

HUESPED  
Responsabilidad: datos de un huésped/cliente (DNI, nombre, apellido, correo). Se usa tanto para titulares de reserva como para las personas realmente hospedadas en el check-in.

RESERVA  
Responsabilidad: representar una reserva de habitación por un rango de fechas.  
Convención de fechas: intervalo \[entrada, salida). Entrada y salida iguales implica 0 noches y se rechaza.  
Atributos clave: idReserva, numeroHabitacion, dniResponsable, cantidadHuespedes, fechaInicio, fechaSalida, grupoReserva, precioNoche (snapshot), tarifaPorPersona, fechaCreacion, fechaVencimientoValida, horaLimiteCheckIn.  
Estado derivado (método Estado(FechaHora)):

* Futura: antes del día de check-in, o el día de check-in antes de las 10:00.  
* Tardia: día de check-in desde las 10:00 y sin check-in registrado.  
* EnCurso: después del check-in y antes de fechaSalida.  
* Finalizada: fecha \>= fechaSalida.

Lógica de validez: estaVencida(FechaHora), estaEnVentanaLateCheckin(FechaHora).  
Extensibilidad: ExtenderCheckIn(idReserva, nuevaHoraLimite, precioLate) extiende el vencimiento con precio ajustado. El precio queda congelado al reservar mediante setPrecioSnapshot().

ESTADIA  
Responsabilidad: registro de una estadía real (check-in/check-out efectivos).  
Atributos: idReserva, numeroHabitacion, fechaCheckIn, fechaCheckOut, estado (EnCurso/Finalizada/Cancelada/NoShow), cantidadHuespedes, nombresHuespedes\[\], dnisHuespedes\[\], usuarioCheckIn, usuarioCheckOut, observaciones.  
Relación 1:1 con Reserva (por idReserva) y N:M con Huesped por DNI. \`estadias.dat\` registro de estadías con check-in/out, estado, cantidad de huéspedes, nombres y DNIs de los hospedados.

PAGO  
Responsabilidad: registro de un movimiento económico asociado a una reserva.  
Atributos: id, idReserva, fecha, monto, metodo (Efectivo/Tarjeta/Transferencia/Otro), tipo (Sena/Saldo/Devolucion), usuario, observaciones.  
Tipos de pago:

* Sena: primer pago al reservar.  
* Saldo: pagos posteriores.  
* Devolucion: reintegro por check-out temprano.

Los cargos por noches extra NO se registran automáticamente como pago: quedan pendientes y se cobran desde la acción "Pagar".

GESTORHOTEL (fachada / agregador)  
Responsabilidad: núcleo de lógica de negocio y persistencia.  
Colecciones: habitaciones\[\], huespedes\[\], reservas\[\], estadias\[\], pagos\[\].

* Operaciones: CRUD de habitaciones, huéspedes y reservas.  
* Check-in: RegistrarCheckIn(idReserva, FechaHora, vector\<Huesped\>, usuario). Exige exactamente \`cantidadHuespedes\`, DNIs únicos, registra/actualiza todos los huéspedes y guarda sus DNIs en la estadía. El titular puede no hospedarse, pero sigue siendo cliente por la reserva.  
* Check-out: RegistrarCheckOut(idReserva, Fecha, usuario). Usa la hora efectiva (simulada aunque el simulador esté pausado). Early check-out prorratea noches efectivas (mínimo 1\) y devuelve excedente si corresponde. Late check-out deja el cargo extra pendiente.  
* Pagos: RegistrarPago(idReserva, monto, metodo, FechaHora, usuario, observaciones), TotalPagadoReserva(), SaldoPendienteReserva(id) y SaldoPendienteReserva(id, ahora), CalcularCargosExtraPendientes(). La sobrecarga con FechaHora incluye los cargos por noches extra ya calculados.  
* Baja por no-show: EliminarReservaNoShow() elimina la reserva, libera la habitación y conserva los pagos (el cliente pierde el dinero).  
* Vencimientos:  
  * Estado Tardía desde las 10:00 del día de check-in.  
  * Aviso desde las 10:00 (primer verificación dentro de 10:00-14:59, una vez por reserva).  
  * Baja automática a las 15:00 si no hubo check-in.  
  * Reservas finalizadas sin check-in: diálogo "Dar de baja"/"Mantener"; “Mantener" evita repetir el aviso.  
* Persistencia binaria: habitaciones.dat, huespedes.dat, reservas.dat, reservas\_meta.dat, estadias.dat, pagos.dat. (\`reservas.dat\` conserva su formato histórico; \`reservas\_meta.dat\` guarda ID estable y precio congelado. No se reutilizan IDs referenciados por estadías o pagos.)  
* Estadísticas: CalcularResumen() \-\> ResumenEstadisticas. Incluye ingresos cobrados retenidos de reservas dadas de baja por no-show y saldo pendiente con cargos extra.

SIMULADOR  
Responsabilidad: simulación de tiempo para testing y demostración.

* Tick callback cada segundo, con velocidad configurable.  
* ObtenerHoraActualEfectiva() \-\> FechaHora.  
* Antes del primer Play se usa la hora real; una vez iniciado, la pausa congela la hora simulada.  
* Dispara en WinHotel la verificación de vencimientos.

WINHOTEL (UI principal, wxWidgets)  
Responsabilidad: interfaz gráfica completa.

* Grillas: habitaciones, clientes, reservas, estadías (con filtros).  
* Pestaña "Clientes": columnas DNI, Nombre, Apellido, Correo, Reservas, Estadías; incluye titulares y huéspedes reales. No se permite eliminar un cliente con estadías asociadas.  
* Formularios: alta, baja y modificacion de habitaciones, clientes y reservas.  
* "Modificar" reutiliza el formulario de reservas: solo permite cambiar fecha de salida y cantidad de huéspedes; habitación, DNI y entrada quedan bloqueados.  
* DNI de reserva: wxComboBox editable con autocompletado.  
* Check-in: diálogo con una fila por persona hospedada y datos completos (DNI, nombre, apellido, correo); aviso de check-in tardío desde las 10:00.  
* Pagar: acción separada del check-in; muestra total base, cargos extra y saldo pendiente.  
* Diálogos: Dialog CheckIn, PagoDialog, DialogOpciones (optimizador).  
* Notificaciones automáticas: aviso de vencimiento desde 10:00, baja 15:00, no-show, finalizadas y estadías vencidas sin check-out.  
* Permisos por rol: Admin / Recepcionista / Mantenimiento.

OPTIMIZADOR RESERVAS  
Responsabilidad: búsqueda de habitaciones disponibles para fechas/cantidad dadas. Genera opciones ordenadas por precio/tipo.

SESION / NIVEL USUARIO  
Responsabilidad: autenticación y autorización (Administrador, Recepcionista, Mantenimiento).

## RELACIONES ENTRE CLASES

GestorHotel 1 \---- \* Habitacion       (composición, GestorHotel posee y destruye)  
GestorHotel 1 \---- \* Huesped          (agregación, vector de valores)  
GestorHotel 1 \---- \* Reserva          (agregación, vector de valores)  
GestorHotel 1 \---- \* Estadia          (agregación, vector de valores)  
GestorHotel 1 \---- \* Pago             (agregación, vector de valores)  
Reserva \* \---- 1 Habitacion           (asociación, puntero no propietario, relink al cargar)  
Reserva 1 \---- 1 Huesped (titular)    (asociación por DNI)  
Estadia 1 \---- 1 Reserva              (asociación por idReserva)  
Pago 1 \---- 1 Reserva            (asociación por idReserva; puede quedar huérfano tras baja por no-show)  
Estadia \* \---- \* Huesped              (asociación por DNI en dnisHuespedes\[\])  
WinHotel \---- GestorHotel             (dependencia, usa como modelo)  
WinHotel \---- Simulador               (dependencia, usa para hora efectiva)  
WinHotel \---- OptimizadorReservas     (dependencia, bajo demanda)  
WinHotel \---- Sesion                  (dependencia, permisos UI)