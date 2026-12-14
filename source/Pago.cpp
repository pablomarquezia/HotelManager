#include "Pago.h"

Pago::Pago()
	: m_id(0), m_idReserva(0), m_fecha(), m_monto(0.0f),
	  m_metodo(MetodoPago::Efectivo), m_tipo(TipoPago::Saldo),
	  m_usuario(), m_observaciones() {}

Pago::Pago(unsigned int idReserva, const Fecha& fecha, float monto,
	       MetodoPago metodo, TipoPago tipo, const std::string& usuario,
	       const std::string& observaciones)
	: Pago() {
	setIdReserva(idReserva);
	setFecha(fecha);
	setMonto(monto);
	setMetodo(metodo);
	setTipo(tipo);
	setUsuario(usuario);
	setObservaciones(observaciones);
}

unsigned int Pago::getId() const { return m_id; }
unsigned int Pago::getIdReserva() const { return m_idReserva; }
const Fecha& Pago::getFecha() const { return m_fecha; }
float Pago::getMonto() const { return m_monto; }
MetodoPago Pago::getMetodo() const { return m_metodo; }
TipoPago Pago::getTipo() const { return m_tipo; }
const std::string& Pago::getUsuario() const { return m_usuario; }
const std::string& Pago::getObservaciones() const { return m_observaciones; }

bool Pago::setId(unsigned int id) { m_id = id; return true; }
bool Pago::setIdReserva(unsigned int idReserva) { m_idReserva = idReserva; return true; }
bool Pago::setFecha(const Fecha& fecha) { m_fecha = fecha; return true; }

bool Pago::setMonto(float monto) {
	if (monto < 0.0f) return false;
	m_monto = monto;
	return true;
}

bool Pago::setMetodo(MetodoPago metodo) {
	if (static_cast<unsigned int>(metodo) > static_cast<unsigned int>(MetodoPago::Otro)) {
		return false;
	}
	m_metodo = metodo;
	return true;
}

bool Pago::setTipo(TipoPago tipo) {
	if (static_cast<unsigned int>(tipo) > static_cast<unsigned int>(TipoPago::Devolucion)) {
		return false;
	}
	m_tipo = tipo;
	return true;
}

bool Pago::setUsuario(const std::string& usuario) { m_usuario = usuario; return true; }
bool Pago::setObservaciones(const std::string& observaciones) {
	m_observaciones = observaciones;
	return true;
}
