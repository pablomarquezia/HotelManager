#include "ReservaRepository.h"
#include <fstream>

namespace {
	template <typename T>
	bool EscribirBinario(std::ofstream& out, const T& valor) {
		out.write(reinterpret_cast<const char*>(&valor), sizeof(T));
		return out.good();
	}

	template <typename T>
	bool LeerBinario(std::ifstream& in, T& valor) {
		in.read(reinterpret_cast<char*>(&valor), sizeof(T));
		return in.good();
	}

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

bool ReservaRepository::CargarReservas(std::vector<Reserva>& reservas, const std::string& ruta) {
	std::ifstream in(ruta, std::ios::binary);
	if (!in) return false;

	reservas.clear();

	unsigned int cantidad = 0;
	in.read(reinterpret_cast<char*>(&cantidad), sizeof(cantidad));
	if (!in) return false;

	for (unsigned int i = 0; i < cantidad; ++i) {
		unsigned int numero_habitacion = 0;
		unsigned int dni = 0;
		unsigned int cant_huespedes = 0;
		unsigned int grupo = 0;
		Fecha fechaIn;
		Fecha fechaOut;

		in.read(reinterpret_cast<char*>(&numero_habitacion), sizeof(numero_habitacion));
		in.read(reinterpret_cast<char*>(&dni), sizeof(dni));
		in.read(reinterpret_cast<char*>(&cant_huespedes), sizeof(cant_huespedes));
		in.read(reinterpret_cast<char*>(&grupo), sizeof(grupo));
		in.read(reinterpret_cast<char*>(&fechaIn), sizeof(Fecha));
		in.read(reinterpret_cast<char*>(&fechaOut), sizeof(Fecha));
		if (!in) break;

		// m_habitacion se relinkea después de cargar todas las habitaciones
		reservas.push_back(Reserva(nullptr, numero_habitacion, dni, cant_huespedes, fechaIn, fechaOut, grupo));
	}

	return true;
}

bool ReservaRepository::GuardarReservas(const std::vector<Reserva>& reservas, const std::string& ruta) {
	std::ofstream out;
	if (!AbrirArchivoTemporal(out, ruta)) return false;

	unsigned int cantidad = static_cast<unsigned int>(reservas.size());
	out.write(reinterpret_cast<const char*>(&cantidad), sizeof(cantidad));

	for (const Reserva& r : reservas) {
		unsigned int numero_habitacion = r.getNumeroHabitacion();
		unsigned int dni = r.getDniResponsable();
		unsigned int cant_huespedes = r.getCantidadHuespedes();
		unsigned int grupo = r.getGrupoReserva();
		Fecha fechaIn = r.getFechaInicio();
		Fecha fechaOut = r.getFechaSalida();

		out.write(reinterpret_cast<const char*>(&numero_habitacion), sizeof(numero_habitacion));
		out.write(reinterpret_cast<const char*>(&dni), sizeof(dni));
		out.write(reinterpret_cast<const char*>(&cant_huespedes), sizeof(cant_huespedes));
		out.write(reinterpret_cast<const char*>(&grupo), sizeof(grupo));
		out.write(reinterpret_cast<const char*>(&fechaIn), sizeof(Fecha));
		out.write(reinterpret_cast<const char*>(&fechaOut), sizeof(Fecha));
	}

	return FinalizarArchivoTemporal(out, ruta);
}

bool ReservaRepository::CargarMeta(std::vector<ReservaMeta>& meta, const std::string& ruta) {
	meta.clear();
	std::ifstream in(ruta.c_str(), std::ios::binary);
	if (!in) return false;

	unsigned int cantidad = 0;
	if (!LeerBinario(in, cantidad)) {
		return false;
	}

	for (unsigned int i = 0; i < cantidad; ++i) {
		ReservaMeta m;
		unsigned int id = 0;
		float precioNoche = 0.0f;
		unsigned int porPersona = 0;
		if (!LeerBinario(in, id) || !LeerBinario(in, precioNoche) ||
		    !LeerBinario(in, porPersona)) {
			meta.clear();
			return false;
		}
		m.setId(id);
		m.setPrecioNoche(precioNoche);
		m.setTarifaPorPersona(porPersona != 0);
		meta.push_back(m);
	}

	return true;
}

bool ReservaRepository::GuardarMeta(const std::vector<Reserva>& reservas, const std::string& ruta) {
	std::ofstream out;
	if (!AbrirArchivoTemporal(out, ruta)) return false;

	unsigned int cantidad = static_cast<unsigned int>(reservas.size());
	if (!EscribirBinario(out, cantidad)) {
		return false;
	}

	for (const Reserva& r : reservas) {
		unsigned int id = r.getIdReserva();
		float precio = r.getPrecioNoche();
		unsigned int porPersona = r.getTarifaPorPersona() ? 1u : 0u;
		if (!EscribirBinario(out, id) || !EscribirBinario(out, precio) ||
		    !EscribirBinario(out, porPersona)) {
			return false;
		}
	}

	return FinalizarArchivoTemporal(out, ruta);
}