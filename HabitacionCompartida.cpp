#include "HabitacionCompartida.h"

HabitacionCompartida::HabitacionCompartida(unsigned int numero, unsigned int piso, unsigned int capacidad,
										   float precio, bool disponible)
	: Habitacion(numero, piso, capacidad, precio, disponible) {}

float HabitacionCompartida::CalcularTarifa(unsigned int noches, unsigned int cantHuespedes) const {
	return m_precio * noches * cantHuespedes;
}

TipoHabitacion HabitacionCompartida::Tipo() const {
	return TipoHabitacion::Compartida;
}
