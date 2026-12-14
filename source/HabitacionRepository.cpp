#include "HabitacionRepository.h"
#include "HabitacionSuite.h"
#include "HabitacionCompartida.h"
#include <fstream>

namespace {
	bool AbrirArchivoTemporal(std::ofstream& out, const std::string& ruta) {
		out.open((ruta + ".tmp").c_str(), std::ios::binary | std::ios::trunc);
		return out.good();
	}

	bool FinalizarArchivoTemporal(std::ofstream& out, const std::string& ruta) {
		out.close();
		if (!out) {
			std::remove((ruta + ".tmp").c_str());
			return false;
		}
		if (std::rename((ruta + ".tmp").c_str(), ruta.c_str()) != 0) {
			std::remove((ruta + ".tmp").c_str());
			return false;
		}
		return true;
	}
}

bool HabitacionRepository::Guardar(const std::vector<Habitacion*>& habitaciones, const std::string& ruta) {
	std::ofstream out;
	if (!AbrirArchivoTemporal(out, ruta)) return false;

	unsigned int cantidad = static_cast<unsigned int>(habitaciones.size());
	out.write(reinterpret_cast<const char*>(&cantidad), sizeof(cantidad));

	for (const Habitacion* h : habitaciones) {
		EscribirHabitacion(out, h);
	}

	return FinalizarArchivoTemporal(out, ruta);
}

bool HabitacionRepository::Cargar(std::vector<Habitacion*>& habitaciones, const std::string& ruta) {
	std::ifstream in(ruta, std::ios::binary);
	if (!in) return false;

	for (Habitacion* h : habitaciones) {
		delete h;
	}
	habitaciones.clear();

	unsigned int cantidad = 0;
	in.read(reinterpret_cast<char*>(&cantidad), sizeof(cantidad));
	if (!in) return false;

	for (unsigned int i = 0; i < cantidad; ++i) {
		Habitacion* h = LeerHabitacion(in);
		if (h != nullptr) {
			habitaciones.push_back(h);
		} else {
			break;
		}
	}

	return true;
}

void HabitacionRepository::EscribirHabitacion(std::ofstream& out, const Habitacion* h) {
	TipoHabitacion tipo = h->Tipo();
	out.write(reinterpret_cast<const char*>(&tipo), sizeof(tipo));

	unsigned int numero = h->getNumero();
	unsigned int piso = h->getPiso();
	unsigned int capacidad = h->getCapacidad();
	float precio = h->getPrecio();
	bool disponible = h->getDisponibilidad();

	out.write(reinterpret_cast<const char*>(&numero), sizeof(numero));
	out.write(reinterpret_cast<const char*>(&piso), sizeof(piso));
	out.write(reinterpret_cast<const char*>(&capacidad), sizeof(capacidad));
	out.write(reinterpret_cast<const char*>(&precio), sizeof(precio));
	out.write(reinterpret_cast<const char*>(&disponible), sizeof(disponible));

	if (tipo == TipoHabitacion::Suite) {
		const HabitacionSuite* hs = static_cast<const HabitacionSuite*>(h);
		bool premium = hs->getServicioPremium();
		float interes = hs->getInteresServicio();
		out.write(reinterpret_cast<const char*>(&premium), sizeof(premium));
		out.write(reinterpret_cast<const char*>(&interes), sizeof(interes));
	}
}

Habitacion* HabitacionRepository::LeerHabitacion(std::ifstream& in) {
	TipoHabitacion tipo;
	unsigned int numero = 0, piso = 0, capacidad = 0;
	float precio = 0.0f;
	bool disponible = true;

	in.read(reinterpret_cast<char*>(&tipo), sizeof(tipo));
	in.read(reinterpret_cast<char*>(&numero), sizeof(numero));
	in.read(reinterpret_cast<char*>(&piso), sizeof(piso));
	in.read(reinterpret_cast<char*>(&capacidad), sizeof(capacidad));
	in.read(reinterpret_cast<char*>(&precio), sizeof(precio));
	in.read(reinterpret_cast<char*>(&disponible), sizeof(disponible));
	if (!in) return nullptr;

	Habitacion* h = nullptr;

	if (tipo == TipoHabitacion::Estandar) {
		h = new Habitacion(numero, piso, capacidad, precio, disponible);
	} else if (tipo == TipoHabitacion::Suite) {
		bool premium = false;
		float interes = 0.0f;
		in.read(reinterpret_cast<char*>(&premium), sizeof(premium));
		in.read(reinterpret_cast<char*>(&interes), sizeof(interes));
		if (!in) return nullptr;
		h = new HabitacionSuite(numero, piso, capacidad, precio, disponible, premium, interes);
	} else if (tipo == TipoHabitacion::Compartida) {
		h = new HabitacionCompartida(numero, piso, capacidad, precio, disponible);
	}

	return h;
}