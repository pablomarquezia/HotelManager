#ifndef RESERVA_H
#define RESERVA_H

#include "Fecha.h"
#include "FechaHora.h"

class Habitacion; // forward declaration: en el .h solo usamos Habitacion*

enum class EstadoReserva {
	Futura,
	EnCurso,
	Finalizada,
	Tardia  // check-in day, past 10:00, no check-in done
};

std::string EstadoReservaAString(EstadoReserva estado);

class Reserva {
public:
	Reserva();
	Reserva(Habitacion* habitacion, unsigned int num_habitacion, unsigned int dni,
			unsigned int cantidad, Fecha fechaIn, Fecha fechaOut, unsigned int grupo = 0);

	unsigned int CalcularNoches() const;
	float CalcularTotal() const;

	// Estado derivado de las fechas y hora: no se persiste.
	EstadoReserva Estado(const FechaHora& ahora) const;

	Habitacion* getHabitacion() const;
	unsigned int getNumeroHabitacion() const;
	unsigned int getDniResponsable() const;
	unsigned int getCantidadHuespedes() const;
	Fecha getFechaInicio() const;
	Fecha getFechaSalida() const;
	unsigned int getGrupoReserva() const;
	unsigned int getIdReserva() const;
	float getPrecioNoche() const;
	bool getTarifaPorPersona() const;

	// --- Campos de validez y check-in (simulador de tiempo) ---
	FechaHora getFechaCreacion() const;
	FechaHora getFechaVencimientoValida() const;
	unsigned int getHoraLimiteCheckIn() const;
	bool getEsLateCheckin() const;
	float getPrecioLateCheckin() const;
	float getPrecioNormal() const;

	void setFechaCreacion(const FechaHora& fc);
	void setFechaVencimientoValida(const FechaHora& fv);
	void setHoraLimiteCheckIn(unsigned int hl);
	void setEsLateCheckin(bool lc);
	void setPrecioLateCheckin(float plc);
	void setPrecioNormal(float pn);

	// Indica si la reserva ya venció su período de validez (no se hizo check-in a tiempo)
	bool estaVencida(const FechaHora& ahora) const;
	// Indica si la reserva está en su ventana de late check-in (pasó la hora límite normal pero no el vencimiento)
	bool estaEnVentanaLateCheckin(const FechaHora& ahora) const;

	void setHabitacion(Habitacion* habitacion);
	void setGrupoReserva(unsigned int grupo);
	void setFechaSalida(const Fecha& fechaSalida);
	void setCantidadHuespedes(unsigned int cantidad);
	void setIdReserva(unsigned int id);
	// Guarda la tarifa vigente al momento de reservar. Si tarifaPorPersona
	// es true, el total se calcula por huésped (habitaciones compartidas).
	void setPrecioSnapshot(float precioNoche, bool tarifaPorPersona);

private:
	Habitacion* m_habitacion;           // runtime, se relinkea al cargar
	unsigned int m_numero_habitacion;   // se persiste
	unsigned int m_dni_huesped_responsable;
	unsigned int m_cantidad_huespedes;
	unsigned int m_grupo_reserva;       // 0 = reserva independiente (sin grupo)
	unsigned int m_id_reserva;          // identidad estable para pagos/estadías
	float m_precio_noche;               // tarifa congelada al reservar
	bool m_tarifa_por_persona;
	Fecha m_fecha_inicio;
	Fecha m_fecha_salida;

	// --- Campos de validez y check-in (simulador de tiempo) ---
	FechaHora m_fecha_creacion;           // cuándo se creó la reserva
	FechaHora m_fecha_vencimiento_valida; // hasta cuándo se puede hacer check-in
	unsigned int m_hora_limite_checkin;   // hora límite del día para check-in normal (ej. 12)
	bool m_es_late_checkin;               // true si ya se pasó a late check-in
	float m_precio_late_checkin;          // precio ajustado para late check-in
	float m_precio_normal;                // precio normal de primera noche
};

#endif
