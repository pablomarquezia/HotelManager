#ifndef OPTIMIZADORRESERVAS_H
#define OPTIMIZADORRESERVAS_H

#include <vector>
#include "GestorHotel.h"
#include "Fecha.h"
#include "Habitacion.h"

struct Propuesta {
	std::vector<Habitacion*> habitaciones;
	std::vector<unsigned int> personas;
	unsigned int personasTotales;
	unsigned int capacidadTotal;
	unsigned int capacidadDesaprovechada;
	double porcentajeOcupacion;
	float precioPorNoche;
	float precioTotalPeriodo;
	unsigned int noches;
	unsigned int piso;
};

struct Resultado {
	std::vector<Propuesta> opciones;
};

class OptimizadorReservas {
public:
	explicit OptimizadorReservas(const GestorHotel& gestor);

	Resultado GenerarOpciones(unsigned int personasTotales,
							  const Fecha& checkIn,
							  const Fecha& checkOut) const;

private:
	const GestorHotel& m_gestor;

	std::vector<Habitacion*> FiltrarDisponibles(const Fecha& checkIn,
												 const Fecha& checkOut) const;

	bool DistribuirPersonas(const std::vector<Habitacion*>& habs,
							unsigned int personasTotales,
							const Fecha& checkIn,
							const Fecha& checkOut,
							std::vector<unsigned int>& personas) const;

	float CalcularPrecioTotal(const std::vector<Habitacion*>& habs,
							  const std::vector<unsigned int>& personas,
							  unsigned int noches) const;

	Propuesta BuscarMejorCombinacionGlobal(unsigned int personasTotales,
										   const Fecha& checkIn,
										   const Fecha& checkOut) const;

	std::vector<Propuesta> BuscarMejoresCombinacionesPorPiso(unsigned int personasTotales,
															 const Fecha& checkIn,
															 const Fecha& checkOut) const;

	bool OrdenarPropuestas(const Propuesta& a, const Propuesta& b) const;

	bool SonMismaCombinacion(const Propuesta& a, const Propuesta& b) const;
};

#endif
