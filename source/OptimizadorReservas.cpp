#include "OptimizadorReservas.h"

#include <algorithm>
#include <cmath>

namespace {

unsigned int CalcularNoches(const Fecha& checkIn, const Fecha& checkOut) {
	long diff = checkOut.aDias() - checkIn.aDias();
	return diff > 0 ? static_cast<unsigned int>(diff) : 0;
}

} // namespace

OptimizadorReservas::OptimizadorReservas(const GestorHotel& gestor)
	: m_gestor(gestor) {}

std::vector<Habitacion*> OptimizadorReservas::FiltrarDisponibles(
	const Fecha& checkIn,
	const Fecha& checkOut) const {
	std::vector<Habitacion*> disponibles;
	for (Habitacion* h : m_gestor.getHabitaciones()) {
		if (!h->getDisponibilidad()) continue;
		if (m_gestor.HabitacionCapacidadLibreEnRango(h->getNumero(), checkIn, checkOut) == 0)
			continue;
		disponibles.push_back(h);
	}
	std::sort(disponibles.begin(), disponibles.end(),
		[](Habitacion* a, Habitacion* b) {
			if (a->getPrecio() != b->getPrecio())
				return a->getPrecio() < b->getPrecio();
			return a->getNumero() < b->getNumero();
		});
	return disponibles;
}

bool OptimizadorReservas::DistribuirPersonas(
	const std::vector<Habitacion*>& habs,
	unsigned int personasTotales,
	const Fecha& checkIn,
	const Fecha& checkOut,
	std::vector<unsigned int>& personas) const {
	personas.assign(habs.size(), 0);
	unsigned int restante = personasTotales;
	for (size_t i = 0; i < habs.size() && restante > 0; ++i) {
		unsigned int cap = m_gestor.HabitacionCapacidadLibreEnRango(
			habs[i]->getNumero(), checkIn, checkOut);
		unsigned int asignar = (cap < restante) ? cap : restante;
		personas[i] = asignar;
		restante -= asignar;
	}
	return restante == 0;
}

float OptimizadorReservas::CalcularPrecioTotal(
	const std::vector<Habitacion*>& habs,
	const std::vector<unsigned int>& personas,
	unsigned int noches) const {
	float total = 0.0f;
	for (size_t i = 0; i < habs.size(); ++i) {
		total += habs[i]->CalcularTarifa(noches, personas[i]);
	}
	return total;
}

Propuesta OptimizadorReservas::BuscarMejorCombinacionGlobal(
	unsigned int personasTotales,
	const Fecha& checkIn,
	const Fecha& checkOut) const {
	std::vector<Habitacion*> disponibles = FiltrarDisponibles(checkIn, checkOut);
	unsigned int noches = CalcularNoches(checkIn, checkOut);
	size_t n = disponibles.size();

	Propuesta mejor;
	bool tieneMejor = false;

	auto EvaluarCombinacion = [&](const std::vector<Habitacion*>& combo) {
		unsigned int capTotal = 0;
		for (Habitacion* h : combo) {
			capTotal += m_gestor.HabitacionCapacidadLibreEnRango(
				h->getNumero(), checkIn, checkOut);
		}
		if (capTotal < personasTotales) return;

		std::vector<unsigned int> personas;
		if (!DistribuirPersonas(combo, personasTotales, checkIn, checkOut, personas))
			return;

		float precioTotal = CalcularPrecioTotal(combo, personas, noches);
		Propuesta prop;
		prop.setHabitaciones(combo);
		prop.setPersonas(personas);
		prop.setPersonasTotales(personasTotales);
		prop.setCapacidadTotal(capTotal);
		prop.setCapacidadDesaprovechada(capTotal - personasTotales);
		prop.setPorcentajeOcupacion((capTotal > 0) ? (static_cast<double>(personasTotales) / capTotal * 100.0) : 0.0);
		prop.setPrecioPorNoche(precioTotal / (noches > 0 ? noches : 1));
		prop.setPrecioTotalPeriodo(precioTotal);
		prop.setNoches(noches);

		// Piso: 0 si mezcla, nro de piso si todas son del mismo piso
		unsigned int piso = combo[0]->getPiso();
		bool mismoPiso = true;
		for (Habitacion* h : combo) {
			if (h->getPiso() != piso) { mismoPiso = false; break; }
		}
		prop.setPiso(mismoPiso ? piso : 0);

		if (!tieneMejor || OrdenarPropuestas(prop, mejor)) {
			mejor = prop;
			tieneMejor = true;
		}
	};

	// 1 habitación
	for (size_t i = 0; i < n; ++i) {
		std::vector<Habitacion*> combo = { disponibles[i] };
		EvaluarCombinacion(combo);
	}
	// 2 habitaciones
	for (size_t i = 0; i < n; ++i) {
		for (size_t j = i + 1; j < n; ++j) {
			std::vector<Habitacion*> combo = { disponibles[i], disponibles[j] };
			EvaluarCombinacion(combo);
		}
	}
	// 3 habitaciones
	for (size_t i = 0; i < n; ++i) {
		for (size_t j = i + 1; j < n; ++j) {
			for (size_t k = j + 1; k < n; ++k) {
				std::vector<Habitacion*> combo = { disponibles[i], disponibles[j], disponibles[k] };
				EvaluarCombinacion(combo);
			}
		}
	}

	return mejor;
}

std::vector<Propuesta> OptimizadorReservas::BuscarMejoresCombinacionesPorPiso(
	unsigned int personasTotales,
	const Fecha& checkIn,
	const Fecha& checkOut) const {
	std::vector<Habitacion*> disponibles = FiltrarDisponibles(checkIn, checkOut);

	// Agrupar por piso
	std::vector<unsigned int> pisos;
	for (Habitacion* h : disponibles) {
		bool encontrado = false;
		for (unsigned int p : pisos) {
			if (p == h->getPiso()) { encontrado = true; break; }
		}
		if (!encontrado) pisos.push_back(h->getPiso());
	}
	std::sort(pisos.begin(), pisos.end());

	std::vector<Propuesta> mejoresPorPiso;
	for (unsigned int piso : pisos) {
		std::vector<Habitacion*> habsPiso;
		for (Habitacion* h : disponibles) {
			if (h->getPiso() == piso) habsPiso.push_back(h);
		}

		size_t n = habsPiso.size();
		Propuesta mejor;
		bool tieneMejor = false;

		auto EvaluarCombinacion = [&](const std::vector<Habitacion*>& combo) {
			unsigned int capTotal = 0;
			for (Habitacion* h : combo) {
				capTotal += m_gestor.HabitacionCapacidadLibreEnRango(
					h->getNumero(), checkIn, checkOut);
			}
			if (capTotal < personasTotales) return;

			std::vector<unsigned int> personas;
			if (!DistribuirPersonas(combo, personasTotales, checkIn, checkOut, personas))
				return;

			unsigned int noches = CalcularNoches(checkIn, checkOut);
			float precioTotal = CalcularPrecioTotal(combo, personas, noches);
			Propuesta prop;
			prop.setHabitaciones(combo);
			prop.setPersonas(personas);
			prop.setPersonasTotales(personasTotales);
			prop.setCapacidadTotal(capTotal);
			prop.setCapacidadDesaprovechada(capTotal - personasTotales);
			prop.setPorcentajeOcupacion((capTotal > 0) ? (static_cast<double>(personasTotales) / capTotal * 100.0) : 0.0);
			prop.setPrecioPorNoche(precioTotal / (noches > 0 ? noches : 1));
			prop.setPrecioTotalPeriodo(precioTotal);
			prop.setNoches(noches);
			prop.setPiso(piso);

			if (!tieneMejor || OrdenarPropuestas(prop, mejor)) {
				mejor = prop;
				tieneMejor = true;
			}
		};

		// 1 habitación
		for (size_t i = 0; i < n; ++i) {
			std::vector<Habitacion*> combo = { habsPiso[i] };
			EvaluarCombinacion(combo);
		}
		// 2 habitaciones
		for (size_t i = 0; i < n; ++i) {
			for (size_t j = i + 1; j < n; ++j) {
				std::vector<Habitacion*> combo = { habsPiso[i], habsPiso[j] };
				EvaluarCombinacion(combo);
			}
		}
		// 3 habitaciones
		for (size_t i = 0; i < n; ++i) {
			for (size_t j = i + 1; j < n; ++j) {
				for (size_t k = j + 1; k < n; ++k) {
					std::vector<Habitacion*> combo = { habsPiso[i], habsPiso[j], habsPiso[k] };
					EvaluarCombinacion(combo);
				}
			}
		}

		if (tieneMejor) mejoresPorPiso.push_back(mejor);
	}

	std::sort(mejoresPorPiso.begin(), mejoresPorPiso.end(),
			  [this](const Propuesta& a, const Propuesta& b) {
				  return OrdenarPropuestas(a, b);
			  });
	return mejoresPorPiso;
}

bool OptimizadorReservas::OrdenarPropuestas(const Propuesta& a, const Propuesta& b) const {
	if (a.getPrecioTotalPeriodo() != b.getPrecioTotalPeriodo())
		return a.getPrecioTotalPeriodo() < b.getPrecioTotalPeriodo();
	if (a.getHabitaciones().size() != b.getHabitaciones().size())
		return a.getHabitaciones().size() < b.getHabitaciones().size();
	return a.getCapacidadDesaprovechada() < b.getCapacidadDesaprovechada();
}

bool OptimizadorReservas::SonMismaCombinacion(const Propuesta& a, const Propuesta& b) const {
	if (a.getHabitaciones().size() != b.getHabitaciones().size()) return false;
	for (size_t i = 0; i < a.getHabitaciones().size(); ++i) {
		bool encontrado = false;
		for (size_t j = 0; j < b.getHabitaciones().size(); ++j) {
			if (a.getHabitaciones()[i]->getNumero() == b.getHabitaciones()[j]->getNumero()) {
				encontrado = true;
				break;
			}
		}
		if (!encontrado) return false;
	}
	return true;
}

Resultado OptimizadorReservas::GenerarOpciones(unsigned int personasTotales,
												 const Fecha& checkIn,
												 const Fecha& checkOut) const {
	Resultado resultado;

	// Opción 1: mejor combinación global
	Propuesta opcion1 = BuscarMejorCombinacionGlobal(personasTotales, checkIn, checkOut);
	if (opcion1.getHabitaciones().empty()) return resultado;
	resultado.getOpciones().push_back(opcion1);

	// Opciones 2 y 3: mejores del mismo piso, excluyendo la Opción 1
	std::vector<Propuesta> porPiso = BuscarMejoresCombinacionesPorPiso(personasTotales, checkIn, checkOut);
	for (const Propuesta& p : porPiso) {
		if (resultado.getOpciones().size() >= 3) break;
		if (SonMismaCombinacion(p, opcion1)) continue;
		bool yaAgregada = false;
		for (const Propuesta& existente : resultado.getOpciones()) {
			if (SonMismaCombinacion(p, existente)) { yaAgregada = true; break; }
		}
		if (!yaAgregada) resultado.getOpciones().push_back(p);
	}

	return resultado;
}
