#ifndef GESTORHOTEL_H
#define GESTORHOTEL_H

#include <string>
#include <vector>
#include "Fecha.h"
#include "FechaHora.h"
#include "Habitacion.h"
#include "Huesped.h"
#include "Reserva.h"
#include "Estadia.h"
#include "Pago.h"

#include "HabitacionRepository.h"
#include "HuespedRepository.h"
#include "ReservaRepository.h"
#include "EstadiaRepository.h"
#include "PagoRepository.h"

using namespace std;

enum class ResultadoOperacion {
	Correcto,
	DatosInvalidos,
	YaExiste,
	NoExiste,
	TieneReservas,
	TieneDatosAsociados
};

enum class FiltroTipoHabitacion {
	Todas,
	Estandar,
	Suite,
	Compartida
};

class ResumenEstadisticas {
private:
	unsigned int m_total;
	unsigned int m_disponibles;
	unsigned int m_reservas;
	unsigned int m_estadiasActivas;
	unsigned int m_huespedesHospedados;
	float m_ingresos;
	float m_ingresosCobrados;
	float m_saldoPendiente;

public:
	ResumenEstadisticas()
		: m_total(0), m_disponibles(0), m_reservas(0), m_estadiasActivas(0),
		  m_huespedesHospedados(0), m_ingresos(0.0f), m_ingresosCobrados(0.0f),
		  m_saldoPendiente(0.0f) {}

	unsigned int getTotal() const { return m_total; }
	unsigned int getDisponibles() const { return m_disponibles; }
	unsigned int getReservas() const { return m_reservas; }
	unsigned int getEstadiasActivas() const { return m_estadiasActivas; }
	unsigned int getHuespedesHospedados() const { return m_huespedesHospedados; }
	float getIngresos() const { return m_ingresos; }
	float getIngresosCobrados() const { return m_ingresosCobrados; }
	float getSaldoPendiente() const { return m_saldoPendiente; }

	void setTotal(unsigned int v) { m_total = v; }
	void setDisponibles(unsigned int v) { m_disponibles = v; }
	void setReservas(unsigned int v) { m_reservas = v; }
	void setEstadiasActivas(unsigned int v) { m_estadiasActivas = v; }
	void setHuespedesHospedados(unsigned int v) { m_huespedesHospedados = v; }
	void setIngresos(float v) { m_ingresos = v; }
	void setIngresosCobrados(float v) { m_ingresosCobrados = v; }
	void setSaldoPendiente(float v) { m_saldoPendiente = v; }
};

class GestorHotel {
public:
	GestorHotel();

	void CargarDesdeArchivo();
	void GuardarEnArchivo();

	Habitacion* BuscarHabitacion(unsigned int numero) const;
	ResultadoOperacion AgregarHabitacion(Habitacion* h);
	ResultadoOperacion AgregarHuesped(const Huesped& h);
	ResultadoOperacion AgregarReserva(const Reserva& r);
	const vector<Habitacion*>& getHabitaciones() const;
	const vector<Huesped>& getHuespedes() const;
	const vector<Reserva>& getReservas() const;
	const vector<Estadia>& getEstadias() const;
	const vector<Pago>& getPagos() const;
	const Reserva* BuscarReservaPorId(unsigned int idReserva) const;
	Reserva* BuscarReservaPorId(unsigned int idReserva);
	const Estadia* BuscarEstadiaPorReserva(unsigned int idReserva) const;
	bool ReservaTieneDatosAsociados(unsigned int idReserva) const;
	float TotalPagadoReserva(unsigned int idReserva) const;
	float SaldoPendienteReserva(unsigned int idReserva) const;
	// Incluye los cargos por noches extra calculados hasta "ahora".
	float SaldoPendienteReserva(unsigned int idReserva, const FechaHora& ahora) const;

	// Validaciones de reglas de negocio
	ResultadoOperacion validarHuesped(const Huesped& h) const;
	ResultadoOperacion validarHabitacion(const Habitacion* h) const;
	ResultadoOperacion validarReserva(const Reserva& r) const;

	// Modificaciones y bajas
	ResultadoOperacion ModificarHabitacion(unsigned int numero, Habitacion* nueva);
	ResultadoOperacion EliminarHabitacion(unsigned int numero);
	bool HabitacionTieneReservas(unsigned int numero) const;
	bool HabitacionDisponibleEnRango(unsigned int numero, const Fecha& checkIn,
	                                 const Fecha& checkOut,
	                                 unsigned int cantidadHuespedes = 1) const;
	unsigned int HabitacionCapacidadLibreEnRango(unsigned int numero,
	                                             const Fecha& checkIn,
	                                             const Fecha& checkOut) const;

	// Disponibilidad y resumen de estado para una fecha concreta.
	bool HabitacionDisponibleHoy(unsigned int numero, const Fecha& hoy,
	                             unsigned int cantidadHuespedes = 1) const;
	ResumenEstadisticas CalcularResumen(FiltroTipoHabitacion filtro, const Fecha& hoy) const;

	const Huesped* BuscarHuesped(unsigned int dni) const;
	const Huesped* BuscarHuesped(const std::string& dniBuscado) const; // una mejor implementacion
	ResultadoOperacion ModificarHuesped(unsigned int dni, const Huesped& datos);
	ResultadoOperacion EliminarHuesped(unsigned int dni);
	bool HuespedTieneReservas(unsigned int dni) const;
	bool HuespedTieneEstadias(unsigned int dni) const;

	ResultadoOperacion EliminarReserva(size_t indice);
	// Baja forzada para reservas que vencieron sin check-in. Conserva los pagos
	// registrados (el cliente pierde el dinero si habia pagado).
	ResultadoOperacion EliminarReservaNoShow(unsigned int idReserva);
	ResultadoOperacion RegistrarCheckIn(unsigned int idReserva, const FechaHora& fechaHora,
	                                    const vector<Huesped>& huespedes,
	                                    const string& usuario);
	ResultadoOperacion RegistrarCheckOut(unsigned int idReserva, const Fecha& fecha,
	                                     const string& usuario);
	ResultadoOperacion RegistrarPago(unsigned int idReserva, float monto,
	                                 MetodoPago metodo, const FechaHora& fechaHora,
	                                 const string& usuario,
	                                 const string& observaciones = "");
	// Modifica la salida y la cantidad de huéspedes de una reserva. Si se
	// extiende la estadía o se suman huéspedes, valida disponibilidad excluyendo
	// la propia reserva; si solo se acorta o se reducen huéspedes, no hace falta.
	ResultadoOperacion ModificarReserva(size_t indice, const Fecha& nuevaSalida,
	                                    unsigned int nuevaCantidadHuespedes);
	ResultadoOperacion ModificarReservaSalida(size_t indice, const Fecha& nuevaSalida);
	std::vector<size_t> BuscarReservasPorGrupo(unsigned int grupo) const;

	// --- Simulador de tiempo: vencimiento de reservas ---
	// Reservas cuyo dia de check-in es hoy y deben avisarse desde las 10:00.
	std::vector<unsigned int> ReservasParaAvisoVencimiento(const FechaHora& ahora) const;
	// Reservas cuyo dia de check-in es hoy y deben darse de baja a las 15:00.
	std::vector<unsigned int> ReservasParaBajaPorVencimiento(const FechaHora& ahora) const;
	// Reservas finalizadas sin check-in registrado.
	std::vector<unsigned int> ReservasFinalizadasSinCheckIn(const FechaHora& ahora) const;
	// Devuelve los índices de reservas vencidas (pasó fechaVencimientoValida y no hay check-in)
	std::vector<size_t> ReservasVencidas(const FechaHora& ahora) const;
	// Devuelve los índices de reservas en ventana de late check-in
	std::vector<size_t> ReservasEnVentanaLateCheckin(const FechaHora& ahora) const;
	// Extender check-in a hora límite tarde (ej. 15:00 o 16:00) con precio ajustado
	ResultadoOperacion ExtenderCheckIn(unsigned int idReserva, unsigned int nuevaHoraLimite,
	                                     float precioLate);
	// Verificar si una reserva puede hacerse check-in en la fecha/hora dada
	bool EsValidaParaCheckIn(unsigned int idReserva, const FechaHora& fechaHora) const;
	// Devuelve los índices de reservas cuyo día de check-in es hoy y no tienen estadía aún
	std::vector<size_t> ReservasListasParaCheckIn(const FechaHora& ahora) const;
	// Devuelve los índices de reservas con estadía EnCurso cuya fechaSalida programada ya pasó
	std::vector<size_t> ReservasConEstadiaVencidaSinCheckOut(const Fecha& hoy) const;

	// Calcula cargos extra pendientes para una reserva (early check-in + late check-out)
	// que aún no se hayan registrado como pagos.
	float CalcularCargosExtraPendientes(unsigned int idReserva, const FechaHora& ahora) const;

	// Crea una reserva validando disponibilidad y estableciendo fechas de creación/vencimiento.
	// Devuelve Correcto si se creó, DatosInvalidos si hay problema de datos/disponibilidad,
	// NoExiste si no existe la habitación.
	ResultadoOperacion CrearReserva(unsigned int numeroHabitacion, unsigned int dni,
	                                unsigned int cantidadHuespedes,
	                                const Fecha& checkIn, const Fecha& checkOut,
	                                const FechaHora& ahoraEfectiva);

	// Realiza el check-out de una reserva. Incluye validaciones de fechas y saldo pendiente.
	// 'forzarSalidaPasada' permite hacer check-out aunque hoy > fecha de salida programada.
	// Devuelve Correcto, NoExiste, DatosInvalidos (saldo pendiente o fechas invalidas),
	// YaExiste (check-out ya registrado).
	ResultadoOperacion RealizarCheckOut(size_t indiceReserva, const Fecha& fecha,
	                                    const std::string& usuario,
	                                    bool forzarSalidaPasada = false);

	// Devuelve información resumida de cada huésped para mostrar en el grid (conteos de reservas/estadias).
	struct InfoHuespedGrid {
		unsigned int dni;
		std::string nombre;
		std::string apellido;
		std::string correo;
		unsigned int cantReservas;
		unsigned int cantEstadias;
	};
	std::vector<InfoHuespedGrid> ObtenerInfoHuespedesGrid() const;

	// Devuelve el desglose de pago de una reserva para mostrar en el diálogo de pago.
	// Incluye cargos por noches extra pendientes (no registrados aún como pagos).
	struct DesglosePago {
		float totalBase = 0.0f;
		float cargosExtra = 0.0f;
		float totalConExtras = 0.0f;
		float pagado = 0.0f;
		float pendiente = 0.0f;
		float montoSugerido = 0.0f;
	};
	DesglosePago CalcularDesglosePago(unsigned int idReserva, const FechaHora& ahora) const;

	// Procesa las bajas automáticas de reservas vencidas (no-show a las 15:00).
	// Devuelve los IDs de reservas dadas de baja (para mostrar mensaje en UI).
	std::vector<unsigned int> ProcesarBajasVencimiento(const FechaHora& ahora);

	~GestorHotel();

private:
	void RelinkearReservas();
	void AsignarIdYPrecio(Reserva& reserva);
	Estadia* BuscarEstadiaPorReservaMutable(unsigned int idReserva);
	unsigned int HabitacionOcupacionMaximaPorNoche(unsigned int numero) const;
	bool HabitacionTieneReservasSolapadas(unsigned int numero) const;

	// Persistencia (política mínima: guardar al mutar con éxito; best effort).
	void GuardarHabitaciones();
	void GuardarHuespedes();
	void GuardarReservas();
	void GuardarEstadias();
	void GuardarPagos();
	void GuardarTodo();

	// Repositories: encapsulan toda la persistencia de .dat
	HabitacionRepository m_habitacionRepo;
	HuespedRepository m_huespedRepo;
	ReservaRepository m_reservaRepo;
	EstadiaRepository m_estadiaRepo;
	PagoRepository m_pagoRepo;

	vector<Habitacion*> m_habitaciones;
	vector<Huesped> m_huespedes;
	vector<Reserva> m_reservas;
	vector<Estadia> m_estadias;
	vector<Pago> m_pagos;
	unsigned int m_siguiente_id_reserva;
	unsigned int m_siguiente_id_pago;
};

#endif
