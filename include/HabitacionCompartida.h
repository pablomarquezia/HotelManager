#ifndef HABITACIONCOMPARTIDA_H
#define HABITACIONCOMPARTIDA_H
#include "Habitacion.h"

class HabitacionCompartida : public Habitacion {
public:
	HabitacionCompartida(unsigned int numero, unsigned int piso, unsigned int capacidad, float precio, bool disponible=true);
	float CalcularTarifa (unsigned int noches, unsigned int cantHuespedes) const override;
	TipoHabitacion Tipo ( ) const override;
};

#endif

