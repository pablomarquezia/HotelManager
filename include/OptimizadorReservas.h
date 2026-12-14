#ifndef OPTIMIZADORRESERVAS_H
#define OPTIMIZADORRESERVAS_H

#include <vector>
#include "GestorHotel.h"
#include "Fecha.h"
#include "Habitacion.h"

class Propuesta {
private:
	std::vector<Habitacion*> m_habitaciones;
	std::vector<unsigned int> m_personas;
	unsigned int m_personasTotales;
	unsigned int m_capacidadTotal;
	unsigned int m_capacidadDesaprovechada;
	double m_porcentajeOcupacion;
	float m_precioPorNoche;
	float m_precioTotalPeriodo;
	unsigned int m_noches;
	unsigned int m_piso;

public:
	Propuesta()
		: m_personasTotales(0), m_capacidadTotal(0), m_capacidadDesaprovechada(0),
		  m_porcentajeOcupacion(0.0), m_precioPorNoche(0.0f), m_precioTotalPeriodo(0.0f),
		  m_noches(0), m_piso(0) {}

	const std::vector<Habitacion*>& getHabitaciones() const { return m_habitaciones; }
	const std::vector<unsigned int>& getPersonas() const { return m_personas; }
	unsigned int getPersonasTotales() const { return m_personasTotales; }
	unsigned int getCapacidadTotal() const { return m_capacidadTotal; }
	unsigned int getCapacidadDesaprovechada() const { return m_capacidadDesaprovechada; }
	double getPorcentajeOcupacion() const { return m_porcentajeOcupacion; }
	float getPrecioPorNoche() const { return m_precioPorNoche; }
	float getPrecioTotalPeriodo() const { return m_precioTotalPeriodo; }
	unsigned int getNoches() const { return m_noches; }
	unsigned int getPiso() const { return m_piso; }

	void setHabitaciones(const std::vector<Habitacion*>& h) { m_habitaciones = h; }
	void setPersonas(const std::vector<unsigned int>& p) { m_personas = p; }
	void setPersonasTotales(unsigned int v) { m_personasTotales = v; }
	void setCapacidadTotal(unsigned int v) { m_capacidadTotal = v; }
	void setCapacidadDesaprovechada(unsigned int v) { m_capacidadDesaprovechada = v; }
	void setPorcentajeOcupacion(double v) { m_porcentajeOcupacion = v; }
	void setPrecioPorNoche(float v) { m_precioPorNoche = v; }
	void setPrecioTotalPeriodo(float v) { m_precioTotalPeriodo = v; }
	void setNoches(unsigned int v) { m_noches = v; }
	void setPiso(unsigned int v) { m_piso = v; }
};

class Resultado {
private:
	std::vector<Propuesta> m_opciones;

public:
	Resultado() = default;
	explicit Resultado(const std::vector<Propuesta>& opciones) : m_opciones(opciones) {}

	const std::vector<Propuesta>& getOpciones() const { return m_opciones; }
	std::vector<Propuesta>& getOpciones() { return m_opciones; }
	void setOpciones(const std::vector<Propuesta>& opciones) { m_opciones = opciones; }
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