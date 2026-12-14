#include "Reserva.h"
#include "Habitacion.h"

Reserva::Reserva()
	: m_habitacion(nullptr),
	  m_numero_habitacion(0),
	  m_dni_huesped_responsable(0),
	  m_cantidad_huespedes(0),
	  m_grupo_reserva(0),
	  m_id_reserva(0),
	  m_precio_noche(0.0f),
	  m_tarifa_por_persona(false),
	  m_fecha_inicio(),
	  m_fecha_salida(),
	  m_fecha_creacion(),
	  m_fecha_vencimiento_valida(),
	  m_hora_limite_checkin(12),
	  m_es_late_checkin(false),
	  m_precio_late_checkin(0.0f),
	  m_precio_normal(0.0f) {}

Reserva::Reserva(Habitacion* habitacion, unsigned int num_habitacion, unsigned int dni,
				 unsigned int cantidad, Fecha fechaIn, Fecha fechaOut, unsigned int grupo)
	: m_habitacion(habitacion),
	  m_numero_habitacion(num_habitacion),
	  m_dni_huesped_responsable(dni),
	  m_cantidad_huespedes(cantidad),
	  m_grupo_reserva(grupo),
	  m_id_reserva(0),
	  m_precio_noche(0.0f),
	  m_tarifa_por_persona(false),
	  m_fecha_inicio(fechaIn),
	  m_fecha_salida(fechaOut),
	  m_fecha_creacion(FechaHora::Ahora()),
	  m_fecha_vencimiento_valida(FechaHora::Ahora().SumarHoras(24)), // vencimiento a las 24h por defecto
	  m_hora_limite_checkin(12), // check-in normal hasta las 12:00
	  m_es_late_checkin(false),
	  m_precio_late_checkin(0.0f),
	  m_precio_normal(0.0f) {}

unsigned int Reserva::CalcularNoches() const {
	int noches = m_fecha_inicio.CalcularNochesHasta(m_fecha_salida);
	return noches > 0 ? static_cast<unsigned int>(noches) : 0;
}

float Reserva::CalcularTotal() const {
	unsigned int noches = CalcularNoches();

	// Si la reserva tiene tarifa congelada, los cambios posteriores de precio
	// de la habitación no alteran su total histórico.
	if (m_precio_noche > 0.0f) {
		float total = m_precio_noche * noches;
		if (m_tarifa_por_persona) {
			total *= m_cantidad_huespedes;
		}
		return total;
	}

	if (m_habitacion == nullptr) return 0.0f;
	return m_habitacion->CalcularTarifa(noches, m_cantidad_huespedes);
}

EstadoReserva Reserva::Estado(const FechaHora& ahora) const {
	// Si ya pasó la fecha de salida, está finalizada
	if (ahora.getFecha() >= m_fecha_salida) return EstadoReserva::Finalizada;
	
	// Si estamos en el día de check-in
	if (ahora.getFecha() == m_fecha_inicio) {
		// Después de las 10:00 y sin check-in -> Tardía
		if (ahora.getHora() >= 10) return EstadoReserva::Tardia;
		// Antes de las 10:00 -> Futura (aún no empezó el día de check-in para efectos de estado)
		return EstadoReserva::Futura;
	}
	
	// Si la fecha actual es anterior al check-in -> Futura
	if (ahora.getFecha() < m_fecha_inicio) return EstadoReserva::Futura;
	
	// Si la fecha actual es posterior al check-in pero anterior a salida -> En curso
	return EstadoReserva::EnCurso;
}

std::string EstadoReservaAString(EstadoReserva estado) {
	switch (estado) {
		case EstadoReserva::Futura:     return "Futura";
		case EstadoReserva::EnCurso:    return "En curso";
		case EstadoReserva::Finalizada: return "Finalizada";
		case EstadoReserva::Tardia:     return "Tardía";
	}
	return "Desconocido";
}

Habitacion* Reserva::getHabitacion() const {
	return m_habitacion;
}

unsigned int Reserva::getNumeroHabitacion() const {
	return m_numero_habitacion;
}

unsigned int Reserva::getDniResponsable() const {
	return m_dni_huesped_responsable;
}

unsigned int Reserva::getCantidadHuespedes() const {
	return m_cantidad_huespedes;
}

Fecha Reserva::getFechaInicio() const {
	return m_fecha_inicio;
}

Fecha Reserva::getFechaSalida() const {
	return m_fecha_salida;
}

unsigned int Reserva::getGrupoReserva() const {
	return m_grupo_reserva;
}

unsigned int Reserva::getIdReserva() const {
	return m_id_reserva;
}

float Reserva::getPrecioNoche() const {
	return m_precio_noche;
}

bool Reserva::getTarifaPorPersona() const {
	return m_tarifa_por_persona;
}

void Reserva::setGrupoReserva(unsigned int grupo) {
	m_grupo_reserva = grupo;
}

void Reserva::setHabitacion(Habitacion* habitacion) {
	m_habitacion = habitacion;
}

void Reserva::setFechaSalida(const Fecha& fechaSalida) {
	m_fecha_salida = fechaSalida;
}

void Reserva::setCantidadHuespedes(unsigned int cantidad) {
	m_cantidad_huespedes = cantidad;
}

void Reserva::setIdReserva(unsigned int id) {
	m_id_reserva = id;
}

void Reserva::setPrecioSnapshot(float precioNoche, bool tarifaPorPersona) {
	m_precio_noche = precioNoche;
	m_tarifa_por_persona = tarifaPorPersona;
}

// --- Campos de validez y check-in (simulador de tiempo) ---

FechaHora Reserva::getFechaCreacion() const {
	return m_fecha_creacion;
}

FechaHora Reserva::getFechaVencimientoValida() const {
	return m_fecha_vencimiento_valida;
}

unsigned int Reserva::getHoraLimiteCheckIn() const {
	return m_hora_limite_checkin;
}

bool Reserva::getEsLateCheckin() const {
	return m_es_late_checkin;
}

float Reserva::getPrecioLateCheckin() const {
	return m_precio_late_checkin;
}

float Reserva::getPrecioNormal() const {
	return m_precio_normal;
}

void Reserva::setFechaCreacion(const FechaHora& fc) {
	m_fecha_creacion = fc;
}

void Reserva::setFechaVencimientoValida(const FechaHora& fv) {
	m_fecha_vencimiento_valida = fv;
}

void Reserva::setHoraLimiteCheckIn(unsigned int hl) {
	m_hora_limite_checkin = hl;
}

void Reserva::setEsLateCheckin(bool lc) {
	m_es_late_checkin = lc;
}

void Reserva::setPrecioLateCheckin(float plc) {
	m_precio_late_checkin = plc;
}

void Reserva::setPrecioNormal(float pn) {
	m_precio_normal = pn;
}

bool Reserva::estaVencida(const FechaHora& ahora) const {
	// Si ya se hizo check-in (hay estadía), no está vencida
	// La reserva está vencida si pasó la fecha/hora de vencimiento y aún no hay check-in
	return ahora > m_fecha_vencimiento_valida;
}

bool Reserva::estaEnVentanaLateCheckin(const FechaHora& ahora) const {
	// Está en ventana de late check-in si:
	// - Ya pasó la hora límite normal del día del check-in
	// - Pero no ha pasado el vencimiento total
	// - Y aún no es late check-in
	if (m_es_late_checkin) return false;
	if (ahora <= m_fecha_vencimiento_valida) return false;

	// Verificar que estamos en el mismo día del check-in y pasamos la hora límite
	if (m_hora_limite_checkin > 0) {
		FechaHora horaLimite(m_fecha_inicio.getDia(), m_fecha_inicio.getMes(), m_fecha_inicio.getAnio(),
							 m_hora_limite_checkin, 0);
		return ahora > horaLimite && ahora <= m_fecha_vencimiento_valida;
	}
	return false;
}

