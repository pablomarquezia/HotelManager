#include "Habitacion.h"

Habitacion::Habitacion() :
	m_numero(0), m_piso(0), m_capacidad(0), m_precio(0.0f), m_disponible(true) {}

Habitacion::Habitacion (unsigned int numero, unsigned int piso, unsigned int capacidad, float precio, bool disponible) :
	m_numero(numero),
	m_piso(piso),
	m_capacidad(capacidad),
	m_disponible(disponible),
	m_precio(precio)	
	{}
	
float Habitacion::CalcularTarifa (unsigned int noches, unsigned int cantHuespedes) const {
	return noches*m_precio;
}

TipoHabitacion Habitacion::Tipo ( ) const {
	return TipoHabitacion::Estandar;
}

unsigned int Habitacion::getNumero ( ) const {
	return m_numero;
}

unsigned int Habitacion::getPiso ( ) const {
	return m_piso;
}

unsigned int Habitacion::getCapacidad ( ) const {
	return m_capacidad;
}

float Habitacion::getPrecio ( ) const {
	return m_precio;
}

bool Habitacion::getDisponibilidad ( ) const {
	return m_disponible;
}

void Habitacion::Disponibilidad (bool disponibilidad) {
	m_disponible = disponibilidad;
}

