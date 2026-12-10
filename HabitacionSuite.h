#ifndef HABITACIONSUITE_H
#define HABITACIONSUITE_H
#include "Habitacion.h"

class HabitacionSuite : public Habitacion {
public:
	HabitacionSuite();
	HabitacionSuite(unsigned int numero, unsigned int piso, unsigned int capacidad,
					float precio, bool disponible, bool premium, float interesServicio);

	bool getServicioPremium() const;
	float getInteresServicio() const;
	void setServicioPremium(bool premium);
	void setInteresServicio(float interesServicio);

	float CalcularTarifa(unsigned int noches, unsigned int cantHuespedes) const override;
	TipoHabitacion Tipo() const override;

private:
	bool m_servicio_premium;
	float m_interes_servicio; // en porcentaje, ej. 10 = 10%
};

#endif
