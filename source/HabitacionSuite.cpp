#include "HabitacionSuite.h"

HabitacionSuite::HabitacionSuite()
	: Habitacion(), m_servicio_premium(false), m_interes_servicio(0.0f) {}

HabitacionSuite::HabitacionSuite(unsigned int numero, unsigned int piso, unsigned int capacidad,
								 float precio, bool disponible, bool premium, float interesServicio)
	: Habitacion(numero, piso, capacidad, precio, disponible),
	  m_servicio_premium(premium),
	  m_interes_servicio(interesServicio) {}

bool HabitacionSuite::getServicioPremium() const {
	return m_servicio_premium;
}

float HabitacionSuite::getInteresServicio() const {
	return m_interes_servicio;
}

void HabitacionSuite::setServicioPremium(bool premium) {
	m_servicio_premium = premium;
}

void HabitacionSuite::setInteresServicio(float interesServicio) {
	m_interes_servicio = interesServicio;
}

float HabitacionSuite::CalcularTarifa(unsigned int noches, unsigned int cantHuespedes) const {
	(void)cantHuespedes; // la suite se cobra por habitación/noche
	float tarifa = m_precio;
	if (m_servicio_premium) {
		tarifa = m_precio * (1.0f + m_interes_servicio / 100.0f);
	}
	return tarifa * noches;
}

TipoHabitacion HabitacionSuite::Tipo() const {
	return TipoHabitacion::Suite;
}
